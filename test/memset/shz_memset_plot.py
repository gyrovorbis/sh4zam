import sys
import numpy as np
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.colors import LinearSegmentedColormap, TwoSlopeNorm

if len(sys.argv) != 3:
    sys.exit(f"usage: {sys.argv[0]} <memset.csv> <output directory>")

csv, out = sys.argv[1], sys.argv[2]
df = pd.read_csv(csv)

SERIES = {"shz_memset": "#257de0", "memset": "#f47230", "memset_fast": "#00b894"}
REFS = [r for r in ["memset", "memset_fast"] if (df.function == r).any()]
KINDS = [("runtime", "runtime"), ("runtime", "const"), ("const", "runtime"), ("const", "const")]
METRICS = ["uncached", "cached"]
INK, INK2, GRID = "#191919", "#666666", "#e7e7e7"

plt.rcParams.update({
    "font.size": 10, "axes.edgecolor": INK2, "axes.labelcolor": INK2,
    "xtick.color": INK2, "ytick.color": INK2, "text.color": INK,
    "axes.spines.top": False, "axes.spines.right": False,
    "axes.grid": True, "axes.axisbelow": True, "grid.color": GRID, "grid.linewidth": 0.6,
    "figure.facecolor": "white", "axes.facecolor": "white",
})

def kind_name(size, value):
    return f"{size} size, {'constant 0' if value == 'const' else 'runtime value'}"

def pick(d, size, value):
    return d[(d.size_args == size) & (d.value_args == value)]

def finish(fig, title, name):
    fig.suptitle(title, x=0.01, ha="left", fontsize=14, color=INK)
    fig.savefig(f"{out}/{name}.png", dpi=130)
    plt.close(fig)

def curve(ax, s, metric, name, color, ls="-"):
    if s.empty:
        return
    s = s.sort_values("bytes")
    few = len(s) <= 64
    ax.plot(s.bytes, s[metric], color=color, linestyle=ls, linewidth=2 if few else 1.4,
            marker="o" if few else None, markersize=3.5, label=name)

def lines(sub, title, name, tiny=False):
    fig, axes = plt.subplots(len(KINDS), 2, figsize=(14, 4.2 * len(KINDS)), constrained_layout=True)
    for r, kind in enumerate(KINDS):
        d = pick(sub, *kind)
        for c, metric in enumerate(METRICS):
            ax = axes[r][c]
            for fn, color in SERIES.items():
                curve(ax, d[d.function == fn], metric, fn, color)
            ax.set_title(f"{kind_name(*kind)} · {metric}", loc="left", color=INK, fontsize=11)
            ax.set_xlabel("bytes")
            ax.set_ylabel("cycles")
            ax.set_ylim(bottom=0)
            if tiny:
                ax.set_xticks(range(1, 33))
                ax.tick_params(axis="x", labelsize=8)
    axes[0][0].legend(frameon=False, loc="upper left")
    finish(fig, title, name)

def speedup(d, ref, metric, index):
    a = d[d.function == "shz_memset"].set_index(index)[metric]
    b = d[d.function == ref].set_index(index)[metric]
    return b / a

def bars(sub, ref, title, name):
    fig, axes = plt.subplots(len(KINDS), 2, figsize=(15, 4 * len(KINDS)), constrained_layout=True)
    for r, kind in enumerate(KINDS):
        for c, metric in enumerate(METRICS):
            ax = axes[r][c]
            ratio = speedup(pick(sub, *kind), ref, metric, "bytes").sort_index()
            logs = np.log2(ratio.values)
            colors = ["#39c96b" if v >= 1.03 else "#c93945" if v <= 0.97 else "#b8b8b8" for v in ratio.values]
            ax.bar(ratio.index, logs, color=colors, width=0.8)
            for x, v in zip(ratio.index, ratio.values):
                ax.text(x, np.log2(v), f"{v:.2f}", ha="center", va="bottom" if v >= 1 else "top", fontsize=6.5, color=INK)
            lim = max(0.3, np.nanmax(np.abs(logs)) * 1.2)
            ax.set_ylim(-lim, lim)
            ticks = [t for t in [-3, -2, -1, -0.5, 0, 0.5, 1, 2, 3] if abs(t) <= lim]
            ax.set_yticks(ticks, [f"{2**t:.2g}×" for t in ticks])
            ax.axhline(0, color=INK2, linewidth=0.8)
            ax.set_xticks(ratio.index)
            ax.tick_params(axis="x", labelsize=8)
            ax.set_xlabel("bytes")
            ax.set_ylabel(f"speedup vs {ref}")
            ax.set_title(f"{kind_name(*kind)} · {metric}", loc="left", color=INK, fontsize=11)
    finish(fig, title, name)

cmap = LinearSegmentedColormap.from_list("div", ["#7a1c24", "#c93945", "#efefef", "#39c96b", "#1c7a3e"])

def heatmaps(panels, title, name, ref, ylabel):
    piv = [(label, metric, speedup(d, ref, metric, [row, "bytes"]).unstack().sort_index())
           for label, d, row in panels for metric in METRICS]
    lim = max(0.3, max(np.nanmax(np.abs(np.log2(p.values))) for _, _, p in piv))
    norm = TwoSlopeNorm(vmin=-lim, vcenter=0.0, vmax=lim)
    n, cols = piv[0][2].shape
    fig, axes = plt.subplots(len(panels), 2, figsize=(max(15, 0.95 * cols + 3), (0.36 * n + 1.3) * len(panels) + 0.6),
                             constrained_layout=True, squeeze=False)
    for ax, (label, metric, p) in zip(axes.flat, piv):
        im = ax.imshow(np.log2(p.values), cmap=cmap, norm=norm, aspect="auto")
        for i in range(p.shape[0]):
            for j in range(p.shape[1]):
                v = p.values[i, j]
                if np.isfinite(v):
                    ax.text(j, i, f"{v:.2f}", ha="center", va="center", fontsize=7.5,
                            color="white" if abs(np.log2(v)) > lim * 0.6 else INK)
        ax.set_xticks(range(p.shape[1]), p.columns)
        ax.set_yticks(range(p.shape[0]), p.index)
        ax.set_xlabel("bytes")
        ax.set_ylabel(ylabel)
        ax.grid(False)
        ax.set_title(f"{label} · {metric}", loc="left", color=INK, fontsize=11)
    cb = fig.colorbar(im, ax=axes, shrink=0.6, label=f"speedup of shz_memset over {ref}")
    ticks = [t for t in [-3, -2, -1, 0, 1, 2, 3] if abs(t) <= lim]
    cb.set_ticks(ticks, labels=[f"{2**t:.2g}×" for t in ticks])
    finish(fig, title, name)

LEGEND = "(green = GAINZ, red = LOSSEZ)"

small = df[df.workload == "small"]
tiny = small[small.bytes <= 32]
lines(small, "memset, 1–256 bytes, dst 32-byte aligned (Dreamcast, cycles)", "memset_small")
lines(tiny, "memset, 1–32 bytes, dst 32-byte aligned (Dreamcast, cycles)", "memset_tiny", tiny=True)

align = df[df.workload == "align"]
large = df[df.workload == "large"]
typed = df[df.workload.str.startswith("typed")]
TYPES = [("typed_u16", "uint16_t*"), ("typed_u32", "uint32_t*"), ("typed_a8", "alignas(8)*")]

for off, name in [(0, "aligned"), (4, "offset4"), (1, "offset1")]:
    lines(large[large.dst_offset == off],
          f"memset, 256–8192 bytes, dst {'32-byte aligned' if not off else f'{off} past a cache line'} (Dreamcast, cycles)",
          f"memset_large_{name}")

for ref in REFS:
    bars(tiny, ref, f"shz_memset speedup over {ref}, 1–32 bytes, dst 32-byte aligned (green = GAINZ, red = LOSSEZ, gray = within 3%)",
         f"memset_tiny_speedup_vs_{ref}")
    heatmaps([(kind_name(*k), pick(align, *k), "dst_offset") for k in KINDS],
             f"shz_memset speedup over {ref} by size and dst offset, void* {LEGEND}",
             f"memset_alignment_vs_{ref}", ref, "dst offset in cache line")
    common = typed[typed.bytes.isin([1, 2, 3, 4, 6, 7, 8, 12, 15, 16, 20, 24, 28, 31, 32, 40, 48, 56, 64])]
    named = common.assign(pointer=common.workload.map(dict(TYPES)))
    plain = small[small.bytes.isin(common.bytes.unique())].assign(pointer="void*")
    both = pd.concat([plain, named])
    heatmaps([(kind_name(*k), pick(both, *k), "pointer") for k in KINDS],
             f"shz_memset speedup over {ref} by size and pointer type, dst 32-byte aligned {LEGEND}",
             f"memset_typed_vs_{ref}", ref, "pointer type")

for size in ["runtime", "const"]:
    fig, axes = plt.subplots(len(TYPES), 2, figsize=(14, 4.2 * len(TYPES)), constrained_layout=True)
    for r, (workload, label) in enumerate(TYPES):
        d = pick(typed[typed.workload == workload], size, "runtime")
        plain = pick(small[small.bytes.isin(d.bytes.unique())], size, "runtime")
        for c, metric in enumerate(METRICS):
            ax = axes[r][c]
            for fn, color in SERIES.items():
                curve(ax, d[d.function == fn], metric, fn, color)
            curve(ax, plain[plain.function == "shz_memset"], metric, "shz_memset void*", INK2, "--")
            ax.set_title(f"{label} · {metric}", loc="left", color=INK, fontsize=11)
            ax.set_xlabel("bytes")
            ax.set_ylabel("cycles")
            ax.set_ylim(bottom=0)
    axes[0][0].legend(frameon=False, loc="upper left")
    finish(fig, f"memset with typed pointers, {size} size, runtime value, 1–64 bytes (Dreamcast, cycles)", f"memset_typed_{size}")

BUCKETS = [(1, 3), (4, 8), (9, 16), (17, 32), (33, 63), (64, 128), (129, 256), (257, 1024), (1025, 8192)]

def summary():
    void = df[df.workload.isin(["small", "align", "large"])].drop_duplicates(
        ["function", "size_args", "value_args", "dst_offset", "bytes"])
    rows = []
    for size, value in KINDS:
        for aligned in [True, False]:
            d = pick(void, size, value)
            d = d[(d.dst_offset % 4 == 0) == aligned]
            for lo, hi in BUCKETS:
                b = d[d.bytes.between(lo, hi)]
                if b.empty:
                    continue
                row = {"size": size, "value": value, "dst": "4-byte aligned" if aligned else "unaligned", "bytes": f"{lo}-{hi}"}
                for ref in REFS:
                    for metric in METRICS:
                        s = speedup(b, ref, metric, ["dst_offset", "bytes"])
                        row[f"{ref}_{metric}"] = round(float(np.exp(np.log(s).mean())), 3)
                rows.append(row)
    return pd.DataFrame(rows)

table = summary()
table.to_csv(f"{out}/summary.csv", index=False)
print(table.to_string(index=False))
