// Benchmarks page generator.
//
//   node scripts/gen-benchmarks.mjs import <hw-log> <version> <toolchain> <flags>
//       Parses a Dreamcast test-scenario log into src/data/benchmarks.json.
//   node scripts/gen-benchmarks.mjs
//       Writes src/content/docs/benchmarks.md from src/data/benchmarks.json.

import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const ROOT = path.dirname(path.dirname(fileURLToPath(import.meta.url)));
const DATA = path.join(ROOT, 'src/data/benchmarks.json');
const PAGE = path.join(ROOT, 'src/content/docs/benchmarks.md');
const INDEX = path.join(ROOT, 'public/api/index.json');

const API_ORDER = ['scalar', 'trig', 'vector', 'quat', 'xmtrx', 'matrix', 'complex', 'mem'];
const API_TITLE = { scalar: 'Scalar', trig: 'Trigonometry', vector: 'Vector', quat: 'Quaternion', xmtrx: 'XMTRX', matrix: 'Matrix', complex: 'Complex', mem: 'Memory' };
const INTERNAL_REF = /^(shz|pFn$|x$|(init_)?rotat\w* \+|transpose \+)/;
const EXCLUDED_CASES = new Set(['shz_mem_test_suite::memcpy_fast', 'shz_scalar_test_suite::opaquef']);

function parseLog(text) {
	const out = [];
	let suite = null, kase = null, rows = [];
	for (const line of text.split('\n')) {
		let m = line.match(/\[ RUN\s+\]: (shz_\w+_test_suite)::(\w+)$/);
		if (m) { [suite, kase, rows] = [m[1], m[2], []]; continue; }
		m = line.match(/^\s*(.*?) \[\s*(UNCACHED|CACHED)\] :\s*(\d+)\/\s*\d+ cc/);
		if (m && kase) { rows.push([m[1].trim(), m[2], Number(m[3])]); continue; }
		m = line.match(/\[\s*(EQUAL|GAINZ|APPROX|SKETCH|LOSSEZ)\s*\]: [\d.]+x \/ [\d.]+x/);
		if (m && kase && rows.length) {
			const names = [...new Set(rows.map((r) => r[0]))];
			const get = (n, k) => rows.find((r) => r[0] === n && r[1] === k)?.[2];
			if (names.length === 2)
				out.push({ suite, case: kase, shz: names[0], ref: names[1],
					shz_unc: get(names[0], 'UNCACHED'), shz_cac: get(names[0], 'CACHED'),
					ref_unc: get(names[1], 'UNCACHED'), ref_cac: get(names[1], 'CACHED') });
			rows = [];
		}
	}
	return out;
}

function cname(r, syms) {
	const suite = r.suite.replace(/^shz_|_test_suite$/g, '');
	const lbl = r.shz;
	if (suite === 'mem') {
		const m = lbl.match(/^shz::memcpy s\+(\d+)\s+d\+(\d+)/);
		if (m) return [`shz_memcpy`, `${r.case === 'memcpy_alignment_sweep' ? 256 : 512} B, src+${m[1]} dst+${m[2]}`];
		if (lbl === 'pFn') return [{ memcpy_sq_32: 'shz_sq_memcpy32', memcpy_sq_32_xmtrx: 'shz_sq_memcpy32_xmtrx' }[r.case] ?? `shz_${r.case}`, '4 KB'];
	}
	const m = lbl.match(/^(shz::[\w:<>]+|shz_\w+)\s*(.*)$/);
	let [base, rest] = m ? [m[1], m[2].trim()] : [lbl, ''];
	const u16 = rest.includes('(uint16_t)');
	rest = rest.replace('(uint16_t)', '').replace('(shz::vec3)', '').replace('()', '').trim();
	if (/^\[.*\]$|^\(.*\)$/.test(rest)) rest = rest.slice(1, -1);
	let c = base.startsWith('shz_') ? base : 'shz_' + base.slice(5).split('::').map((p) => p.replace('normalized', 'normalize')).join('_');
	const t = c.match(/^shz_xmtrx_trace<(\d)>$/);
	if (t) c = `shz_xmtrx_trace_${t[1]}x${t[1]}`;
	if (u16) c += '_u16';
	c = { shz_quat_inverse: 'shz_quat_inv', shz_quat_transform: 'shz_quat_transform_vec3' }[c] ?? c;
	if (!syms.has(c)) {
		const snake = r.case.replace(/(?<=[a-z0-9])([A-Z])/g, '_$1').toLowerCase().replace('normalized', 'normalize');
		const cand = suite === 'xmtrx' ? `shz_xmtrx_${r.case}` : suite === 'matrix' ? `shz_mat4x4_${r.case}` : `shz_${snake}`;
		if (syms.has(cand)) c = cand;
	}
	if (rest === 'unaligned') [c, rest] = ['shz_xmtrx_load_apply_unaligned_4x4', ''];
	if (rest === '3x3' && c.includes('load_apply_store')) [c, rest] = ['shz_xmtrx_load_apply_store_3x3', ''];
	if (rest === 'x4') rest = '×4';
	return [c, rest];
}

function importLog([logPath, version, toolchain, flags]) {
	if (!logPath || !version || !toolchain || !flags) {
		console.error('usage: gen-benchmarks.mjs import <hw-log> <version> <toolchain> <flags>');
		process.exit(1);
	}
	const index = JSON.parse(fs.readFileSync(INDEX, 'utf8'));
	const syms = new Map(index.symbols.map((s) => [s.name, s.module]));
	const rows = [];
	const unresolved = new Set();
	for (const r of parseLog(fs.readFileSync(logPath, 'utf8'))) {
		if (INTERNAL_REF.test(r.ref) || EXCLUDED_CASES.has(`${r.suite}::${r.case}`)) continue;
		const [routine, variant] = cname(r, syms);
		if (!syms.has(routine)) unresolved.add(routine);
		rows.push({ api: r.suite.replace(/^shz_|_test_suite$/g, ''), routine, variant,
			reference: r.ref === 'scalar' ? 'scalar C' : r.ref,
			shz_cached: r.shz_cac, ref_cached: r.ref_cac, shz_uncached: r.shz_unc, ref_uncached: r.ref_unc });
	}
	if (unresolved.size) {
		console.error(`gen-benchmarks: not public API: ${[...unresolved].join(', ')}`);
		process.exit(1);
	}
	fs.mkdirSync(path.dirname(DATA), { recursive: true });
	fs.writeFileSync(DATA, JSON.stringify({ version, toolchain, flags, rows }, null, '\t') + '\n');
	console.log(`gen-benchmarks: ${rows.length} benchmarks -> ${path.relative(ROOT, DATA)}`);
}

const fmt = (v) => `${v.toFixed(2)}×`;
const bold = (s, on) => (on ? `**${s}**` : s);
const geomean = (xs) => Math.exp(xs.reduce((a, x) => a + Math.log(x), 0) / xs.length);

function writePage() {
	const data = JSON.parse(fs.readFileSync(DATA, 'utf8'));
	const index = fs.existsSync(INDEX) ? JSON.parse(fs.readFileSync(INDEX, 'utf8')) : { symbols: [] };
	const modules = new Map(index.symbols.map((s) => [s.name, s.module]));
	const rows = data.rows.map((r) => ({ ...r, cac: r.ref_cached / r.shz_cached, unc: r.ref_uncached / r.shz_uncached }));
	const faster = rows.filter((r) => r.cac >= 1.05 || r.unc >= 1.05).length;
	const routines = new Set(rows.map((r) => r.routine)).size;

	const out = [
		'---',
		'title: Benchmarks',
		`description: SH4ZAM ${data.version} cycle counts on a real Dreamcast, against newlib, cglm, raymath, std::complex and plain C for every benchmarked routine`,
		'---',
		'',
		`Every number on this page was measured on a physical Dreamcast with the SH4 performance counters, using SH4ZAM ${data.version}'s own test scenario. Each SH4ZAM routine runs back-to-back, in the same test case, against the C code it replaces: newlib's libm, [cglm](https://github.com/recp/cglm), raymath, \`std::complex\`, KallistiOS, or a plain C loop.`,
		'',
		`The build used **${data.toolchain}** with a stock KallistiOS \`environ.sh\` (no \`-ffast-math\`, LTO or \`-mlra\`) and SH4ZAM's default CMake Release configuration, which compiles SH4ZAM and the references with \`${data.flags}\`. Speedup is reference cycles ÷ SH4ZAM cycles, so higher is better. **Cached** runs each call with warm caches; **uncached** flushes the instruction and operand caches before each call. Each cell gives the speedup, then SH4ZAM's cycles vs the reference's. Bold means at least 1.05× faster.`,
		'',
		`| | |`,
		`|---|--:|`,
		`| Benchmarks | ${rows.length} |`,
		`| Routines | ${routines} |`,
		`| Faster than the reference (cached or uncached) | ${faster} |`,
		`| Geometric mean speedup, cached | ${fmt(geomean(rows.map((r) => r.cac)))} |`,
		`| Geometric mean speedup, uncached | ${fmt(geomean(rows.map((r) => r.unc)))} |`,
		'',
		'Numbers are updated for every release. Accuracy and preconditions differ between routines, and some are fast approximations: check a routine\'s API page before swapping it in.',
		'',
	];

	out.push('<div class="shz-bench">', '');
	for (const api of API_ORDER) {
		const sel = rows.filter((r) => r.api === api).sort((a, b) => b.cac - a.cac || b.unc - a.unc);
		if (!sel.length) continue;
		out.push(`## ${API_TITLE[api]}`, '', `Geometric mean: ${fmt(geomean(sel.map((r) => r.cac)))} cached, ${fmt(geomean(sel.map((r) => r.unc)))} uncached.`, '');
		out.push('| Routine | Reference | Cached | Uncached |', '|---|---|--:|--:|');
		for (const r of sel) {
			const mod = modules.get(r.routine);
			const name = mod ? `[\`${r.routine}()\`](/api/${mod}/${r.routine}/)` : `\`${r.routine}()\``;
			const ref = r.reference.replace(/\|/g, '\\|');
			const cell = (x, s, ref) => `${bold(fmt(x), x >= 1.05)}<br/>${s} vs ${ref} cc`;
			out.push(`| ${name}${r.variant ? ` ${r.variant.replace(/\|/g, '\\|')}` : ''} | \`${ref}\` | ${cell(r.cac, r.shz_cached, r.ref_cached)} | ${cell(r.unc, r.shz_uncached, r.ref_uncached)} |`);
		}
		out.push('');
	}
	out.push('</div>', '');
	out.push('## Reproducing', '', 'Build the test scenario with `make tests` and run it on a Dreamcast with `make run`; the log prints every benchmark. `node scripts/gen-benchmarks.mjs import <log> <version> <toolchain> <flags>` in `doc/site` turns that log into this page\'s data. See [Testing and Contributing](/guides/testing-and-contributing/).', '');
	fs.writeFileSync(PAGE, out.join('\n'));
	console.log(`gen-benchmarks: ${rows.length} benchmarks -> ${path.relative(ROOT, PAGE)}`);
}

const [mode, ...args] = process.argv.slice(2);
if (mode === 'import') importLog(args);
else writePage();
