import sys
import numpy as np
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.colors import LinearSegmentedColormap, TwoSlopeNorm

if len(sys.argv) != 3:
    sys.exit(f"usage: {sys.argv[0]} <memmove.csv> <output directory>")

csv, out = sys.argv[1], sys.argv[2]
df = pd.read_csv(csv)

SERIES = {"shz_memmove": "#257de0", "memmove": "#f47230", "memmove_fast": "#00b894"}
REFS = [r for r in ["memmove", "memmove_fast"] if (df.function == r).any()]
METRICS = ["uncached", "cached"]
INK, INK2, GRID = "#191919", "#666666", "#e7e7e7"

plt.rcParams.update({
    "font.size": 10, "axes.edgecolor": INK2, "axes.labelcolor": INK2,
    "xtick.color": INK2, "ytick.color": INK2, "text.color": INK,
    "axes.spines.top": False, "axes.spines.right": False,
    "axes.grid": True, "axes.axisbelow": True, "grid.color": GRID, "grid.linewidth": 0.6,
    "figure.facecolor": "white", "axes.facecolor": "white",
})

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

def lines(panels, title, name):
    fig, axes = plt.subplots(len(panels), 2, figsize=(14, 4.2 * len(panels)), constrained_layout=True, squeeze=False)
    for r, (label, d) in enumerate(panels):
        for c, metric in enumerate(METRICS):
            ax = axes[r][c]
            for fn, color in SERIES.items():
                curve(ax, d[d.function == fn], metric, fn, color)
            ax.set_title(f"{label} · {metric}", loc="left", color=INK, fontsize=11)
            ax.set_xlabel("bytes")
            ax.set_ylabel("cycles")
            ax.set_ylim(bottom=0)
    axes[0][0].legend(frameon=False, loc="upper left")
    finish(fig, title, name)

def speedup(d, ref, metric, index):
    a = d[d.function == "shz_memmove"].set_index(index)[metric]
    b = d[d.function == ref].set_index(index)[metric]
    return b / a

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
    cb = fig.colorbar(im, ax=axes, shrink=0.6, label=f"speedup of shz_memmove over {ref}")
    ticks = [t for t in [-3, -2, -1, 0, 1, 2, 3] if abs(t) <= lim]
    cb.set_ticks(ticks, labels=[f"{2**t:.2g}×" for t in ticks])
    finish(fig, title, name)

LEGEND = "(green = GAINZ, red = LOSSEZ)"
APART = int(df.delta.max())
GROUPS = [("apart", APART, "no overlap"), ("4_off", 4, "overlapping, 4 bytes apart"),
          ("2_off", 2, "overlapping, 2 bytes apart"), ("1_off", 1, "overlapping, 1 byte apart")]

def work(name):
    return df[df.workload == name]

def both_ways(d, delta):
    return [("dst above src", d[d.delta == delta]), ("dst below src", d[d.delta == -delta])]

for tag, delta, label in GROUPS:
    lines(both_ways(work("small"), delta), f"memmove, 1–256 bytes, {label} (Dreamcast, cycles)", f"memmove_small_{tag}")
    lines(both_ways(work("large"), delta), f"memmove, 128–4096 bytes, {label} (Dreamcast, cycles)", f"memmove_large_{tag}")

for ref in REFS:
    heatmaps([("runtime size", work("shift"), "delta")],
             f"shz_memmove speedup over {ref} by size and distance (dst - src) {LEGEND}",
             f"memmove_distance_vs_{ref}", ref, "dst - src")
    heatmaps([(f"dst {d:+d}", work("align")[work("align").delta == d], "src_offset") for d in [32, -32]],
             f"shz_memmove speedup over {ref} by size and src offset, buffers 32 bytes apart {LEGEND}",
             f"memmove_alignment_vs_{ref}", ref, "src offset in cache line")
    heatmaps([("constant size", work("const"), "delta")],
             f"shz_memmove speedup over {ref} by constant size and distance (dst - src) {LEGEND}",
             f"memmove_const_vs_{ref}", ref, "dst - src")

BUCKETS = [(1, 3), (4, 15), (16, 31), (32, 63), (64, 127), (128, 256), (257, 1024), (1025, 4096)]
PHASES = {0: "4-byte aligned", 2: "2 off", 1: "1/3 off", 3: "1/3 off"}

def summary():
    d = df[(df.size_args == "runtime")].drop_duplicates(["function", "src_offset", "delta", "bytes"])
    d = d.assign(move=np.where(d.delta.abs() >= d.bytes, "apart", "overlap"),
                 dst=np.where(d.delta > 0, "above", "below"),
                 phase=(d.delta % 4).map(PHASES))
    rows = []
    for (move, dst, phase), g in d.groupby(["move", "dst", "phase"]):
        for lo, hi in BUCKETS:
            b = g[g.bytes.between(lo, hi)]
            if b.empty:
                continue
            row = {"buffers": move, "dst": dst, "phase": phase, "bytes": f"{lo}-{hi}"}
            for ref in REFS:
                for metric in METRICS:
                    s = speedup(b, ref, metric, ["src_offset", "delta", "bytes"])
                    row[f"{ref}_{metric}"] = round(float(np.exp(np.log(s).mean())), 3)
            rows.append(row)
    return pd.DataFrame(rows)

table = summary()
table.to_csv(f"{out}/summary.csv", index=False)
print(table.to_string(index=False))
