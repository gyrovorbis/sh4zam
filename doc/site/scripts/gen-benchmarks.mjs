// Benchmarks page generator.
//
//   node scripts/gen-benchmarks.mjs import <hw-log> <version> <toolchain> <flags>
//       Parses a Dreamcast test-scenario log into src/data/benchmarks.json.
//   node scripts/gen-benchmarks.mjs import-memcpy <bench-output-dir> <version> <toolchain> <flags>
//       Averages memcpy.csv from `make memcpy-bench` into src/data/benchmarks-memcpy.json
//       and converts its plots into public/benchmarks/memcpy/.
//   node scripts/gen-benchmarks.mjs import-memset <bench-output-dir> <version> <toolchain> <flags>
//       Does the same for memset.csv from `make memset-bench`.
//   node scripts/gen-benchmarks.mjs import-memmove <bench-output-dir> <version> <toolchain> <flags>
//       Does the same for memmove.csv from `make memmove-bench`.
//   node scripts/gen-benchmarks.mjs
//       Writes src/content/docs/benchmarks.md, benchmarks/memcpy.md, benchmarks/memset.md
//       and benchmarks/memmove.md from src/data/.

import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const ROOT = path.dirname(path.dirname(fileURLToPath(import.meta.url)));
const DATA = path.join(ROOT, 'src/data/benchmarks.json');
const PAGE = path.join(ROOT, 'src/content/docs/benchmarks.md');
const INDEX = path.join(ROOT, 'public/api/index.json');
const MEMCPY_DATA = path.join(ROOT, 'src/data/benchmarks-memcpy.json');
const MEMCPY_PAGE = path.join(ROOT, 'src/content/docs/benchmarks/memcpy.md');
const MEMCPY_CHARTS = path.join(ROOT, 'public/benchmarks/memcpy');
const MEMSET_DATA = path.join(ROOT, 'src/data/benchmarks-memset.json');
const MEMSET_PAGE = path.join(ROOT, 'src/content/docs/benchmarks/memset.md');
const MEMSET_CHARTS = path.join(ROOT, 'public/benchmarks/memset');
const MEMMOVE_DATA = path.join(ROOT, 'src/data/benchmarks-memmove.json');
const MEMMOVE_PAGE = path.join(ROOT, 'src/content/docs/benchmarks/memmove.md');
const MEMMOVE_CHARTS = path.join(ROOT, 'public/benchmarks/memmove');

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
		const m = lbl.match(/^shz::(memcpy|memset|memmove) (.+?)\s+(\d+)$/);
		if (m) return [`shz_${m[1]}`, `${m[3]} B, ${m[2].replace(/\*/g, '\\*')}`];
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
	c = { shz_quat_inverse: 'shz_quat_inv', shz_quat_transform: 'shz_quat_transform_vec3', shz_quat_scaled: 'shz_quat_scale', shz_quat_conjugated: 'shz_quat_conjugate' }[c] ?? c;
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
	const stock = !/-ffast-math|-flto|-mlra/.test(data.flags);

	const out = [
		'---',
		'title: Benchmarks',
		`description: SH4ZAM ${data.version} cycle counts on a real Dreamcast, against newlib, cglm, raymath, std::complex and plain C for every benchmarked routine`,
		'---',
		'',
		`Every number on this page was measured on a physical Dreamcast with the SH4 performance counters, using SH4ZAM ${data.version}'s own test scenario. Each SH4ZAM routine runs back-to-back, in the same test case, against the C code it replaces: newlib's libm, [cglm](https://github.com/recp/cglm), raymath, \`std::complex\`, KallistiOS, or a plain C loop.`,
		'',
		`The build used **${data.toolchain}** ${stock ? 'with a stock KallistiOS `environ.sh` (no `-ffast-math`, LTO or `-mlra`) and' : 'with'} SH4ZAM's default CMake Release configuration, which compiles SH4ZAM and the references with \`${data.flags}\`. Speedup is reference cycles ÷ SH4ZAM cycles, so higher is better. **Cached** runs each call with warm caches; **uncached** flushes the instruction and operand caches before each call. Each cell gives the speedup, then SH4ZAM's cycles vs the reference's. Bold means at least 1.05× faster.`,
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
		'`shz_memcpy()`, `shz_memset()` and `shz_memmove()` have their own pages with results by size and alignment, plus charts: [memcpy Benchmarks](/benchmarks/memcpy/), [memset Benchmarks](/benchmarks/memset/) and [memmove Benchmarks](/benchmarks/memmove/).',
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

const MEMCPY_SIZES = [8, 32, 64, 128, 256, 1024, 3968];
const MEMCPY_REFS = { memcpy: 'newlib `memcpy()`', memcpy_fast: 'libfastmem `memcpy_fast()`' };
const MEMCPY_KINDS = { runtime: 'Runtime size', const: 'Compile-time size' };
const MEMCPY_ALIGNS = {
	a32: '32-byte aligned',
	a8: '8-byte aligned',
	a4: '4-byte aligned',
	same: 'Unaligned, same offset',
	off2: '2 bytes apart',
	odd: '1 or 3 bytes apart',
};
const MEMCPY_CHART_GROUPS = [
	['Small copies', 'Source and destination are both 32-byte aligned.', [
		['memcpy_tiny_speedup', 'Speedup for every size from 1 to 32 bytes'],
		['memcpy_tiny', 'Cycles for every size from 1 to 32 bytes'],
		['memcpy_small', 'Cycles for every size from 1 to 256 bytes'],
	]],
	['Large copies', '256 to 3968 bytes.', [
		['memcpy_large_aligned', 'Source and destination 32-byte aligned'],
		['memcpy_large_src_unaligned', 'Source 1-byte aligned, destination 32-byte aligned'],
		['memcpy_large_offset1', 'Source 1-byte aligned, destination 4-byte aligned'],
		['memcpy_large_offset2', 'Source 2-byte aligned, destination 32-byte aligned'],
	]],
	['Typed pointers', 'The pointer type tells the compiler the alignment. Sizes are compile-time constants.', [
		['memcpy_typed', '32-bit and 16-bit pointers, 1 to 32 bytes'],
		['memcpy_typed_a8', '8-byte aligned type, 8 to 64 bytes'],
	]],
	['Alignment, against newlib', 'One cell per source and destination alignment. Green is faster than newlib, red is slower.', [
		['memcpy_small_alignment_vs_memcpy', '8, 32 and 96 bytes, runtime sizes'],
		['memcpy_small_alignment_vs_memcpy_const', '8, 32 and 96 bytes, compile-time sizes'],
		['memcpy_mid_alignment_vs_memcpy', '32 to 256 bytes, runtime sizes'],
		['memcpy_mid_alignment_vs_memcpy_const', '32 to 256 bytes, compile-time sizes'],
		['memcpy_alignment_vs_memcpy', '256, 1024 and 3968 bytes, runtime sizes'],
		['memcpy_alignment_vs_memcpy_const', '256, 1024 and 3968 bytes, compile-time sizes'],
	]],
	['Alignment, against libfastmem', 'One cell per source and destination alignment. Green is faster than libfastmem, red is slower.', [
		['memcpy_small_alignment_vs_memcpy_fast', '8, 32 and 96 bytes, runtime sizes'],
		['memcpy_small_alignment_vs_memcpy_fast_const', '8, 32 and 96 bytes, compile-time sizes'],
		['memcpy_mid_alignment_vs_memcpy_fast', '32 to 256 bytes, runtime sizes'],
		['memcpy_mid_alignment_vs_memcpy_fast_const', '32 to 256 bytes, compile-time sizes'],
		['memcpy_alignment_vs_memcpy_fast', '256, 1024 and 3968 bytes, runtime sizes'],
		['memcpy_alignment_vs_memcpy_fast_const', '256, 1024 and 3968 bytes, compile-time sizes'],
	]],
];
const MEMCPY_LZ4_CHART = ['memcpy_lz4', 'LZ4 compression and decompression with each memcpy'];

function alignClass(src, dst) {
	if (src === 32 && dst === 32) return 'a32';
	if (src % 8 === 0 && dst % 8 === 0) return 'a8';
	if (src % 4 === 0 && dst % 4 === 0) return 'a4';
	const x = src ^ dst;
	return x & 1 ? 'odd' : x & 2 ? 'off2' : 'same';
}

const fail = (msg) => {
	console.error(`gen-benchmarks: ${msg}`);
	process.exit(1);
};

function readBenchCsv(name, [dir, version, toolchain, flags]) {
	if (!dir || !version || !toolchain || !flags) {
		console.error(`usage: gen-benchmarks.mjs import-${name} <bench-output-dir> <version> <toolchain> <flags>`);
		process.exit(1);
	}
	const [head, ...lines] = fs.readFileSync(path.join(dir, `${name}.csv`), 'utf8').trim().split(/\r?\n/);
	const cols = head.split(',');
	const csv = lines.map((l) => Object.fromEntries(l.split(',').map((v, i) => [cols[i], /^-?[\d.]+$/.test(v) ? Number(v) : v])));
	if (csv.some((r) => r.unit !== 'cycles')) fail(`${name}.csv was not measured on a Dreamcast`);
	return csv;
}

async function importCharts(name, dir, names, out) {
	const plots = path.join(dir, 'plots');
	const stamp = fs.statSync(path.join(dir, `${name}.csv`)).mtimeMs;
	for (const n of names) {
		const png = path.join(plots, `${n}.png`);
		if (!fs.existsSync(png)) fail(`missing ${png}`);
		if (fs.statSync(png).mtimeMs < stamp) fail(`${png} is older than ${name}.csv, regenerate the plots`);
	}
	for (const f of fs.readdirSync(plots))
		if (f.endsWith('.png') && !names.includes(f.slice(0, -4))) console.warn(`gen-benchmarks: ${f} is not on the page, add it to ${name.toUpperCase()}_CHART_GROUPS`);

	const { default: sharp } = await import('sharp');
	fs.rmSync(out, { recursive: true, force: true });
	fs.mkdirSync(out, { recursive: true });
	await Promise.all(names.map((n) => sharp(path.join(plots, `${n}.png`)).webp({ lossless: true, effort: 6 }).toFile(path.join(out, `${n}.webp`))));
}

const chartLink = (dir, [name, title], level) => [`${level} ${title}`, '', `[![${title}](/benchmarks/${dir}/${name}.webp)](/benchmarks/${dir}/${name}.webp)`, ''];

async function importMemcpy(args) {
	const csv = readBenchCsv('memcpy', args);
	const [dir, version, toolchain, flags] = args;

	const seen = new Map();
	for (const r of csv) {
		if (!['smallalign', 'midalign', 'large'].includes(r.workload) || !MEMCPY_SIZES.includes(r.bytes)) continue;
		const id = [r.function, r.size_args, r.src_align, r.dst_align, r.bytes].join();
		if (!seen.has(id)) seen.set(id, r);
	}
	const points = [];
	for (const kind of Object.keys(MEMCPY_KINDS))
		for (const bytes of MEMCPY_SIZES)
			for (const align of Object.keys(MEMCPY_ALIGNS)) {
				const avg = (fn, metric) => {
					const xs = [...seen.values()].filter((r) => r.function === fn && r.size_args === kind && r.bytes === bytes && alignClass(r.src_align, r.dst_align) === align);
					if (!xs.length) fail(`memcpy.csv has no ${fn} ${kind} ${bytes} B ${align} rows`);
					return Number(geomean(xs.map((r) => r[metric])).toFixed(2));
				};
				const p = { size: kind, bytes, align };
				for (const fn of ['shz_memcpy', ...Object.keys(MEMCPY_REFS)]) p[fn] = { cached: avg(fn, 'cached'), uncached: avg(fn, 'uncached') };
				points.push(p);
			}
	const lz4 = csv.filter((r) => r.workload === 'lz4').map((r) => ({ function: r.function, op: r.size_args, bytes: r.bytes, cached: r.cached, uncached: r.uncached }));
	if (lz4.length !== 6) fail(`expected 6 LZ4 rows in memcpy.csv, found ${lz4.length}`);

	const names = [...MEMCPY_CHART_GROUPS.flatMap(([, , charts]) => charts), MEMCPY_LZ4_CHART].map(([name]) => name);
	await importCharts('memcpy', dir, names, MEMCPY_CHARTS);
	fs.writeFileSync(MEMCPY_DATA, JSON.stringify({ version, toolchain, flags, points, lz4 }, null, '\t') + '\n');
	console.log(`gen-benchmarks: ${points.length} memcpy averages -> ${path.relative(ROOT, MEMCPY_DATA)}, ${names.length} charts -> ${path.relative(ROOT, MEMCPY_CHARTS)}`);
}

function writeMemcpyPage() {
	const data = JSON.parse(fs.readFileSync(MEMCPY_DATA, 'utf8'));
	const speedup = (sel, ref, metric) => geomean(sel.map((p) => p[ref][metric] / p.shz_memcpy[metric]));
	const pair = (sel, ref) => ['cached', 'uncached'].map((m) => speedup(sel, ref, m)).map((x) => bold(fmt(x), x >= 1.05));
	const pick = (f) => data.points.filter((p) => Object.entries(f).every(([k, v]) => p[k] === v));
	const chart = (c, level) => chartLink('memcpy', c, level);

	const out = [
		'---',
		'title: memcpy Benchmarks',
		'description: shz_memcpy() speedups by size and alignment on a real Dreamcast, against newlib memcpy() and libfastmem memcpy_fast(), with charts',
		'editUrl: false',
		'---',
		'',
		'How [`shz_memcpy()`](/api/memory/shz_memcpy/) compares with newlib\'s `memcpy()` and `memcpy_fast()` from libfastmem in kos-ports, measured on a physical Dreamcast with the SH4 performance counters. For every other routine, see [Benchmarks](/benchmarks/).',
		'',
		`- **SH4ZAM:** ${data.version}`,
		`- **Compiler:** ${data.toolchain}`,
		`- **Flags:** \`${data.flags}\``,
		'',
		'Speedup is reference cycles ÷ `shz_memcpy()` cycles, so higher is better and below 1.00× means `shz_memcpy()` is slower. **Cached** runs each copy with warm caches; **uncached** flushes the instruction and operand caches first. Bold means at least 1.05× faster.',
		'',
		'Each copy is measured in several builds that place the code at different addresses, and the median is used. Averages are geometric means.',
		'',
		'## Average speedup',
		'',
		`Averaged over runtime and compile-time sizes of ${MEMCPY_SIZES.join(', ')} bytes. The last row gives each alignment group below equal weight.`,
		'',
		'<div class="shz-bench shz-bench-grid">',
		'',
		'| Alignment | newlib, cached | newlib, uncached | libfastmem, cached | libfastmem, uncached |',
		'|---|--:|--:|--:|--:|',
		...[['32-byte aligned', { align: 'a32' }], ['All alignments', {}]].map(([label, f]) => `| ${label} | ${Object.keys(MEMCPY_REFS).flatMap((ref) => pair(pick(f), ref)).join(' | ')} |`),
		'',
		'</div>',
		'',
		'## Speedup by size and alignment',
		'',
		'Columns are copy sizes in bytes. Each table compares against the one routine in its heading. Each row averages every measured source and destination pair of that kind:',
		'',
		'- **32-, 8- and 4-byte aligned**: both pointers have at least that alignment. Each pair is counted once, in the first row it fits.',
		'- **Unaligned, same offset**: neither pointer is 4-byte aligned, but both are the same distance from a 4-byte boundary.',
		'- **2 bytes apart**, **1 or 3 bytes apart**: how far apart the two pointers are, relative to a 4-byte boundary.',
		'',
	];
	for (const [ref, refTitle] of Object.entries(MEMCPY_REFS))
		for (const [size, kindTitle] of Object.entries(MEMCPY_KINDS)) {
			out.push(`### ${kindTitle}, against ${refTitle}`, '', '<div class="shz-bench shz-bench-grid">', '');
			out.push(`| Alignment | Caches | ${MEMCPY_SIZES.join(' | ')} |`, `|---|--:|${MEMCPY_SIZES.map(() => '--:').join('|')}|`);
			for (const [align, label] of [...Object.entries(MEMCPY_ALIGNS), [null, 'Average']])
				out.push(`| ${label} | cached<br/>uncached | ${MEMCPY_SIZES.map((bytes) => pair(pick({ size, bytes, ...(align && { align }) }), ref).join('<br/>')).join(' | ')} |`);
			out.push('', '</div>', '');
		}

	const lz = (fn, op) => data.lz4.find((r) => r.function === fn && r.op === op);
	out.push('## LZ4', '', `LZ4 built three times, once with each routine as its \`LZ4_memcpy\`, compressing and decompressing ${data.lz4[0].bytes / 1024} KiB of generated text. Speedup is for the whole operation, not only the copies.`, '');
	out.push('<div class="shz-bench shz-bench-grid">', '', '| Operation | newlib, cached | newlib, uncached | libfastmem, cached | libfastmem, uncached |', '|---|--:|--:|--:|--:|');
	for (const op of ['compress', 'decompress'])
		out.push(`| ${op === 'compress' ? 'Compress' : 'Decompress'} | ${Object.keys(MEMCPY_REFS).flatMap((ref) => pair([{ shz_memcpy: lz('shz_memcpy', op), [ref]: lz(ref, op) }], ref)).join(' | ')} |`);
	out.push('', '</div>', '', ...chart(MEMCPY_LZ4_CHART, '###'));

	out.push('## Charts', '', 'Select a chart to open it at full size.', '');
	for (const [title, intro, charts] of MEMCPY_CHART_GROUPS) out.push(`### ${title}`, '', intro, '', ...charts.flatMap((c) => chart(c, '####')));

	out.push('## Reproducing', '', '`make memcpy-bench` builds the benchmark, runs it on a Dreamcast and draws these charts. It needs `KOS_ENV` set to your `environ.sh` and `DC_IP` set to the Dreamcast\'s address; `test/memcpy/shz_memcpy_bench.sh --help` lists the other options. Then, in `doc/site`, `node scripts/gen-benchmarks.mjs import-memcpy ../../build-bench/memcpy_bench/latest <version> <toolchain> <flags>` updates this page.', '');
	fs.mkdirSync(path.dirname(MEMCPY_PAGE), { recursive: true });
	fs.writeFileSync(MEMCPY_PAGE, out.join('\n'));
	console.log(`gen-benchmarks: memcpy -> ${path.relative(ROOT, MEMCPY_PAGE)}`);
}

const MEMSET_SIZES = [8, 16, 32, 64, 128, 256, 1024, 4096];
const MEMSET_TYPED_SIZES = [4, 8, 16, 32, 48, 64];
const MEMSET_REFS = { memset: 'newlib `memset()`', memset_fast: 'libfastmem `memset_fast()`' };
const MEMSET_KINDS = {
	'runtime,runtime': 'Runtime size, runtime value',
	'runtime,const': 'Runtime size, constant 0',
	'const,runtime': 'Compile-time size, runtime value',
	'const,const': 'Compile-time size, constant 0',
};
const MEMSET_ALIGNS = { a32: '32-byte aligned', a8: '8-byte aligned', a4: '4-byte aligned', un: 'Unaligned' };
const MEMSET_POINTERS = { small: '`void*`', typed_u16: '`uint16_t*`', typed_u32: '`uint32_t*`', typed_a8: '8-byte aligned type' };
const MEMSET_CHART_GROUPS = [
	['Small fills', 'The destination is 32-byte aligned.', [
		['memset_tiny_speedup_vs_memset', 'Speedup over newlib for every size from 1 to 32 bytes'],
		['memset_tiny_speedup_vs_memset_fast', 'Speedup over libfastmem for every size from 1 to 32 bytes'],
		['memset_tiny', 'Cycles for every size from 1 to 32 bytes'],
		['memset_small', 'Cycles for every size from 1 to 256 bytes'],
	]],
	['Large fills', '256 to 8192 bytes.', [
		['memset_large_aligned', 'Destination 32-byte aligned'],
		['memset_large_offset4', 'Destination 4 bytes past a cache line'],
		['memset_large_offset1', 'Destination 1 byte past a cache line'],
	]],
	['Alignment', 'One cell per size and destination offset in a cache line. Green is faster than the reference, red is slower.', [
		['memset_alignment_vs_memset', 'Against newlib'],
		['memset_alignment_vs_memset_fast', 'Against libfastmem'],
	]],
	['Typed pointers', 'The pointer type tells the compiler the alignment. The destination is 32-byte aligned.', [
		['memset_typed_vs_memset', 'Speedup over newlib by size and pointer type'],
		['memset_typed_vs_memset_fast', 'Speedup over libfastmem by size and pointer type'],
		['memset_typed_runtime', 'Cycles for runtime sizes from 1 to 64 bytes'],
		['memset_typed_const', 'Cycles for compile-time sizes from 1 to 64 bytes'],
	]],
];

const gridTable = (first, sizes, body) => [
	'<div class="shz-bench shz-bench-grid">', '',
	`| ${first} | Caches | ${sizes.join(' | ')} |`, `|---|--:|${sizes.map(() => '--:').join('|')}|`,
	...body.map(([label, cell]) => `| ${label} | cached<br/>uncached | ${sizes.map((bytes) => cell(bytes).join('<br/>')).join(' | ')} |`),
	'', '</div>', '',
];

const offsetClass = (offset) => (offset % 32 === 0 ? 'a32' : offset % 8 === 0 ? 'a8' : offset % 4 === 0 ? 'a4' : 'un');

async function importMemset(args) {
	const csv = readBenchCsv('memset', args);
	const [dir, version, toolchain, flags] = args;
	const average = (label, match) => {
		const p = {};
		for (const fn of ['shz_memset', ...Object.keys(MEMSET_REFS)]) {
			const xs = csv.filter((r) => r.function === fn && match(r));
			if (!xs.length) fail(`memset.csv has no ${fn} ${label} rows`);
			p[fn] = Object.fromEntries(['cached', 'uncached'].map((m) => [m, Number(geomean(xs.map((r) => r[m])).toFixed(2))]));
		}
		return p;
	};
	const points = [];
	const typed = [];
	for (const kind of Object.keys(MEMSET_KINDS)) {
		const [size, value] = kind.split(',');
		const same = (r) => r.size_args === size && r.value_args === value;
		for (const bytes of MEMSET_SIZES)
			for (const align of Object.keys(MEMSET_ALIGNS))
				points.push({ kind, bytes, align, ...average(`${kind} ${bytes} B ${align}`, (r) => r.workload === 'align' && same(r) && r.bytes === bytes && offsetClass(r.dst_offset) === align) });
		for (const bytes of MEMSET_TYPED_SIZES)
			for (const pointer of Object.keys(MEMSET_POINTERS))
				typed.push({ kind, bytes, pointer, ...average(`${kind} ${bytes} B ${pointer}`, (r) => r.workload === pointer && same(r) && r.bytes === bytes) });
	}

	const names = MEMSET_CHART_GROUPS.flatMap(([, , charts]) => charts).map(([name]) => name);
	await importCharts('memset', dir, names, MEMSET_CHARTS);
	fs.writeFileSync(MEMSET_DATA, JSON.stringify({ version, toolchain, flags, points, typed }, null, '\t') + '\n');
	console.log(`gen-benchmarks: ${points.length + typed.length} memset averages -> ${path.relative(ROOT, MEMSET_DATA)}, ${names.length} charts -> ${path.relative(ROOT, MEMSET_CHARTS)}`);
}

function writeMemsetPage() {
	const data = JSON.parse(fs.readFileSync(MEMSET_DATA, 'utf8'));
	const pair = (sel, ref) => ['cached', 'uncached'].map((m) => geomean(sel.map((p) => p[ref][m] / p.shz_memset[m]))).map((x) => bold(fmt(x), x >= 1.05));
	const pick = (rows, f) => rows.filter((p) => Object.entries(f).every(([k, v]) => p[k] === v));
	const refs = Object.keys(MEMSET_REFS);

	const out = [
		'---',
		'title: memset Benchmarks',
		'description: shz_memset() speedups by size, alignment and pointer type on a real Dreamcast, against newlib memset() and libfastmem memset_fast(), with charts',
		'editUrl: false',
		'---',
		'',
		'How [`shz_memset()`](/api/memory/shz_memset/) compares with newlib\'s `memset()` and `memset_fast()` from libfastmem in kos-ports, measured on a physical Dreamcast with the SH4 performance counters. For every other routine, see [Benchmarks](/benchmarks/).',
		'',
		`- **SH4ZAM:** ${data.version}`,
		`- **Compiler:** ${data.toolchain}`,
		`- **Flags:** \`${data.flags}\``,
		'',
		'Speedup is reference cycles ÷ `shz_memset()` cycles, so higher is better and below 1.00× means `shz_memset()` is slower. **Cached** runs each fill with warm caches; **uncached** flushes the instruction and operand caches first. Bold means at least 1.05× faster.',
		'',
		'Each fill is measured in several builds that place the code at different addresses, and the median is used. Averages are geometric means. These are the default inline version, not [`SHZ_MEMSET_SMALL`](/api/memory/SHZ_MEMSET_SMALL/).',
		'',
		'The compiler may expand a `memset()` call with a compile-time size and value inline instead of calling newlib. Those results compare against whatever it generated.',
		'',
		'## Average speedup',
		'',
		`Fills through a \`void*\` of ${MEMSET_SIZES.join(', ')} bytes. Each row gives the alignment groups below equal weight.`,
		'',
		'<div class="shz-bench shz-bench-grid">',
		'',
		'| Fill | newlib, cached | newlib, uncached | libfastmem, cached | libfastmem, uncached |',
		'|---|--:|--:|--:|--:|',
		...[...Object.entries(MEMSET_KINDS).map(([kind, label]) => [label, { kind }]), ['All fills', {}]].map(([label, f]) => `| ${label} | ${refs.flatMap((ref) => pair(pick(data.points, f), ref)).join(' | ')} |`),
		'',
		'</div>',
		'',
		'## Speedup by size and alignment',
		'',
		'Columns are fill sizes in bytes, through a `void*`. Each table compares against the one routine in its heading. Each row averages every measured destination of that alignment, counted once in the first row it fits.',
		'',
	];
	for (const ref of refs)
		for (const [kind, title] of Object.entries(MEMSET_KINDS))
			out.push(`### ${title}, against ${MEMSET_REFS[ref]}`, '', ...gridTable('Alignment', MEMSET_SIZES, [...Object.entries(MEMSET_ALIGNS), [null, 'Average']].map(([align, label]) => [label, (bytes) => pair(pick(data.points, { kind, bytes, ...(align && { align }) }), ref)])));

	out.push('## Speedup by pointer type', '', 'The same 32-byte aligned destination, filled through different pointer types. `shz_memset()` skips the alignment checks that the type makes unnecessary. Columns are fill sizes in bytes, with a runtime value.', '');
	for (const ref of refs)
		for (const kind of ['runtime,runtime', 'const,runtime'])
			out.push(`### ${MEMSET_KINDS[kind].split(',')[0]} by pointer type, against ${MEMSET_REFS[ref]}`, '', ...gridTable('Pointer', MEMSET_TYPED_SIZES, Object.entries(MEMSET_POINTERS).map(([pointer, label]) => [label, (bytes) => pair(pick(data.typed, { kind, bytes, pointer }), ref)])));

	out.push('## Charts', '', 'Select a chart to open it at full size.', '');
	for (const [title, intro, charts] of MEMSET_CHART_GROUPS) out.push(`### ${title}`, '', intro, '', ...charts.flatMap((c) => chartLink('memset', c, '####')));

	out.push('## Reproducing', '', '`make memset-bench` builds the benchmark, runs it on a Dreamcast and draws these charts. It needs `KOS_ENV` set to your `environ.sh` and `DC_IP` set to the Dreamcast\'s address; `test/memset/shz_memset_bench.sh --help` lists the other options. Then, in `doc/site`, `node scripts/gen-benchmarks.mjs import-memset ../../build-bench/memset_bench/latest <version> <toolchain> <flags>` updates this page.', '');
	fs.mkdirSync(path.dirname(MEMSET_PAGE), { recursive: true });
	fs.writeFileSync(MEMSET_PAGE, out.join('\n'));
	console.log(`gen-benchmarks: memset -> ${path.relative(ROOT, MEMSET_PAGE)}`);
}

const MEMMOVE_SIZES = [8, 16, 32, 64, 128, 256, 1024, 4096];
const MEMMOVE_REFS = { memmove: 'newlib `memmove()`', memmove_fast: 'libfastmem `memmove_fast()`' };
const MEMMOVE_KINDS = { above: 'Overlapping, destination above source', below: 'Overlapping, destination below source', apart: 'Not overlapping' };
const MEMMOVE_ALIGNS = { a4: '4-byte aligned', off2: '2 bytes apart', odd: '1 or 3 bytes apart' };
const MEMMOVE_SIDES = { above: 'Destination above source', below: 'Destination below source' };
const MEMMOVE_CHART_GROUPS = [
	['Small moves', 'Cycles for every size from 1 to 256 bytes. The source is 32-byte aligned, and each chart shows the destination above and below it.', [
		['memmove_small_4_off', 'Buffers 4 bytes apart'],
		['memmove_small_2_off', 'Buffers 2 bytes apart'],
		['memmove_small_1_off', 'Buffers 1 byte apart'],
		['memmove_small_apart', 'Buffers that do not overlap'],
	]],
	['Large moves', 'Cycles for 128 to 4096 bytes. The source is 32-byte aligned.', [
		['memmove_large_4_off', 'Large moves, buffers 4 bytes apart'],
		['memmove_large_2_off', 'Large moves, buffers 2 bytes apart'],
		['memmove_large_1_off', 'Large moves, buffers 1 byte apart'],
		['memmove_large_apart', 'Large moves, buffers that do not overlap'],
	]],
	['Distance', 'One cell per size and distance from source to destination. Green is faster than the reference, red is slower.', [
		['memmove_distance_vs_memmove', 'Distance, against newlib'],
		['memmove_distance_vs_memmove_fast', 'Distance, against libfastmem'],
	]],
	['Alignment', 'One cell per size and source offset in a cache line, with the buffers 32 bytes apart. Green is faster than the reference, red is slower.', [
		['memmove_alignment_vs_memmove', 'Alignment, against newlib'],
		['memmove_alignment_vs_memmove_fast', 'Alignment, against libfastmem'],
	]],
	['Compile-time sizes', 'One cell per size and distance, with the size known at compile time. Green is faster than the reference, red is slower.', [
		['memmove_const_vs_memmove', 'Compile-time sizes, against newlib'],
		['memmove_const_vs_memmove_fast', 'Compile-time sizes, against libfastmem'],
	]],
];

const distanceClass = (delta) => (delta % 4 === 0 ? 'a4' : delta % 2 === 0 ? 'off2' : 'odd');

async function importMemmove(args) {
	const [dir, version, toolchain, flags] = args;
	const csv = readBenchCsv('memmove', args).filter((r) => r.workload === 'shift');
	const apart = Math.max(...csv.map((r) => r.delta));
	if (!(apart >= Math.max(...MEMMOVE_SIZES))) fail('memmove.csv has no buffers that never overlap');
	const average = (label, match) => {
		const p = {};
		for (const fn of ['shz_memmove', ...Object.keys(MEMMOVE_REFS)]) {
			const xs = csv.filter((r) => r.function === fn && match(r));
			if (!xs.length) fail(`memmove.csv has no ${fn} ${label} rows`);
			p[fn] = Object.fromEntries(['cached', 'uncached'].map((m) => [m, Number(geomean(xs.map((r) => r[m])).toFixed(2))]));
		}
		return p;
	};
	const points = [];
	for (const bytes of MEMMOVE_SIZES)
		for (const side of Object.keys(MEMMOVE_SIDES)) {
			const same = (r) => r.bytes === bytes && r.delta > 0 === (side === 'above');
			for (const align of Object.keys(MEMMOVE_ALIGNS))
				points.push({ kind: side, bytes, align, ...average(`${side} ${bytes} B ${align}`, (r) => same(r) && Math.abs(r.delta) < bytes && distanceClass(r.delta) === align) });
			points.push({ kind: 'apart', bytes, side, ...average(`apart ${bytes} B ${side}`, (r) => same(r) && Math.abs(r.delta) === apart) });
		}

	const names = MEMMOVE_CHART_GROUPS.flatMap(([, , charts]) => charts).map(([name]) => name);
	await importCharts('memmove', dir, names, MEMMOVE_CHARTS);
	fs.writeFileSync(MEMMOVE_DATA, JSON.stringify({ version, toolchain, flags, points }, null, '\t') + '\n');
	console.log(`gen-benchmarks: ${points.length} memmove averages -> ${path.relative(ROOT, MEMMOVE_DATA)}, ${names.length} charts -> ${path.relative(ROOT, MEMMOVE_CHARTS)}`);
}

function writeMemmovePage() {
	const data = JSON.parse(fs.readFileSync(MEMMOVE_DATA, 'utf8'));
	const pair = (sel, ref) => ['cached', 'uncached'].map((m) => geomean(sel.map((p) => p[ref][m] / p.shz_memmove[m]))).map((x) => bold(fmt(x), x >= 1.05));
	const pick = (f) => data.points.filter((p) => Object.entries(f).every(([k, v]) => p[k] === v));
	const refs = Object.keys(MEMMOVE_REFS);

	const out = [
		'---',
		'title: memmove Benchmarks',
		'description: shz_memmove() speedups by size, overlap and alignment on a real Dreamcast, against newlib memmove() and libfastmem memmove_fast(), with charts',
		'editUrl: false',
		'---',
		'',
		'How [`shz_memmove()`](/api/memory/shz_memmove/) compares with newlib\'s `memmove()` and `memmove_fast()` from libfastmem in kos-ports, measured on a physical Dreamcast with the SH4 performance counters. For every other routine, see [Benchmarks](/benchmarks/).',
		'',
		`- **SH4ZAM:** ${data.version}`,
		`- **Compiler:** ${data.toolchain}`,
		`- **Flags:** \`${data.flags}\``,
		'',
		'Speedup is reference cycles ÷ `shz_memmove()` cycles, so higher is better and below 1.00× means `shz_memmove()` is slower. **Cached** runs each move with warm caches; **uncached** flushes the instruction and operand caches first. Bold means at least 1.05× faster.',
		'',
		'Each move is measured in several builds that place the code at different addresses. Uncached results use the median, and cached results use the best build, because a routine that shares instruction cache lines with the benchmark itself looks slower than it is. Averages are geometric means.',
		'',
		'Buffers that do not overlap are copied with [`shz_memcpy()`](/api/memory/shz_memcpy/). If they overlap, a destination above the source has to be copied backward, and one below it forward. If you know the buffers never overlap, call `shz_memcpy()` directly.',
		'',
		'## Average speedup',
		'',
		`Moves of ${MEMMOVE_SIZES.join(', ')} bytes, with the size known only at run time and a 32-byte aligned source. Each row gives every cell of its tables below equal weight.`,
		'',
		'<div class="shz-bench shz-bench-grid">',
		'',
		'| Move | newlib, cached | newlib, uncached | libfastmem, cached | libfastmem, uncached |',
		'|---|--:|--:|--:|--:|',
		...Object.entries(MEMMOVE_KINDS).map(([kind, label]) => `| ${label} | ${refs.flatMap((ref) => pair(pick({ kind }), ref)).join(' | ')} |`),
		'',
		'</div>',
		'',
		'## Speedup by size and distance',
		'',
		'Columns are move sizes in bytes. Each table compares against the one routine in its heading. For overlapping buffers, rows are the distance between source and destination, ignoring multiples of 4 bytes, and average every measured distance shorter than the move.',
		'',
	];
	for (const ref of refs)
		for (const [kind, title] of Object.entries(MEMMOVE_KINDS)) {
			const [key, rows] = kind === 'apart' ? ['side', MEMMOVE_SIDES] : ['align', MEMMOVE_ALIGNS];
			out.push(`### ${title}, against ${MEMMOVE_REFS[ref]}`, '', ...gridTable(kind === 'apart' ? 'Position' : 'Distance', MEMMOVE_SIZES, [...Object.entries(rows), [null, 'Average']].map(([row, label]) => [label, (bytes) => pair(pick({ kind, bytes, ...(row && { [key]: row }) }), ref)])));
		}

	out.push('## Charts', '', 'Select a chart to open it at full size.', '');
	for (const [title, intro, charts] of MEMMOVE_CHART_GROUPS) out.push(`### ${title}`, '', intro, '', ...charts.flatMap((c) => chartLink('memmove', c, '####')));

	out.push('## Reproducing', '', '`make memmove-bench` builds the benchmark, runs it on a Dreamcast and draws these charts. It needs `KOS_ENV` set to your `environ.sh` and `DC_IP` set to the Dreamcast\'s address; `test/memmove/shz_memmove_bench.sh --help` lists the other options. Then, in `doc/site`, `node scripts/gen-benchmarks.mjs import-memmove ../../build-bench/memmove_bench/latest <version> <toolchain> <flags>` updates this page.', '');
	fs.mkdirSync(path.dirname(MEMMOVE_PAGE), { recursive: true });
	fs.writeFileSync(MEMMOVE_PAGE, out.join('\n'));
	console.log(`gen-benchmarks: memmove -> ${path.relative(ROOT, MEMMOVE_PAGE)}`);
}

const [mode, ...args] = process.argv.slice(2);
if (mode === 'import') importLog(args);
else if (mode === 'import-memcpy') await importMemcpy(args);
else if (mode === 'import-memset') await importMemset(args);
else if (mode === 'import-memmove') await importMemmove(args);
else {
	writePage();
	writeMemcpyPage();
	writeMemsetPage();
	writeMemmovePage();
}
