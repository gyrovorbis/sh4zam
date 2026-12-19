import sys
import numpy as np
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.colors import LinearSegmentedColormap, TwoSlopeNorm

if len(sys.argv) != 3:
    sys.exit(f"usage: {sys.argv[0]} <memcpy.csv> <output directory>")

csv, out = sys.argv[1], sys.argv[2]
df = pd.read_csv(csv)

SERIES = {"shz_memcpy": "#257de0", "memcpy": "#f47230", "memcpy_fast": "#00b894"}
INK, INK2, GRID = "#191919", "#666666", "#e7e7e7"
ALIGNS = [1, 2, 4, 8, 16, 32]

plt.rcParams.update({
    "font.size": 10, "axes.edgecolor": INK2, "axes.labelcolor": INK2,
    "xtick.color": INK2, "ytick.color": INK2, "text.color": INK,
    "axes.spines.top": False, "axes.spines.right": False,
    "axes.grid": True, "grid.color": GRID, "grid.linewidth": 0.6,
    "figure.facecolor": "white", "axes.facecolor": "white",
})

def lines(sub, title, path, logx=False, tiny=False):
    fig, axes = plt.subplots(2, 2, figsize=(14, 9), constrained_layout=True)
    for r, kind in enumerate(["runtime", "const"]):
        for c, metric in enumerate(["uncached", "cached"]):
            ax = axes[r][c]
            d = sub[sub.size_args == kind]
            for fn, color in SERIES.items():
                s = d[d.function == fn].sort_values("bytes")
                if s.empty:
                    continue
                ax.plot(s.bytes, s[metric], color=color, linewidth=2 if len(s) < 64 else 1.4,
                        marker="o" if len(s) < 64 else None, markersize=4, label=fn)
                ax.annotate(fn, (s.bytes.iloc[-1], s[metric].iloc[-1]), xytext=(6, 0),
                            textcoords="offset points", va="center", fontsize=9, color=INK)
            ax.set_title(f"{kind} size · {metric}", loc="left", color=INK, fontsize=11)
            ax.set_xlabel("bytes")
            ax.set_ylabel("cycles")
            if tiny:
                ys = d[d.function.isin(SERIES.keys())][metric]
                pad = (ys.max() - ys.min()) * 0.06
                ax.set_ylim(ys.min() - pad, ys.max() + pad)
                ax.set_xticks(range(1, 33))
                ax.tick_params(axis="x", labelsize=8)
                for x in range(4, 33, 4):
                    ax.axvline(x, color=GRID, linewidth=2.5, zorder=0)
            else:
                ax.set_ylim(bottom=0)
            if logx:
                ax.set_xscale("log", base=2)
            ax.margins(x=0.08)
    axes[0][0].legend(frameon=False, loc="upper left")
    fig.suptitle(title, x=0.01, ha="left", fontsize=14, color=INK)
    fig.savefig(path, dpi=130)
    plt.close(fig)

small = df[df.workload == "small"]
lines(small, "memcpy, 1–256 bytes, src and dst 32-byte aligned (Dreamcast, cycles)", f"{out}/memcpy_small.png")

tiny = small[small.bytes <= 32]
lines(tiny, "memcpy, 1–32 bytes, src and dst 32-byte aligned (Dreamcast, cycles; y axis zoomed)", f"{out}/memcpy_tiny.png", tiny=True)

def tiny_ratio(path):
    refs = [r for r in ["memcpy", "memcpy_fast"] if (tiny.function == r).any()]
    fig, axes = plt.subplots(2 * len(refs), 2, figsize=(15, 4.2 * len(refs) * 2), constrained_layout=True, squeeze=False)
    for i, ref in enumerate(refs):
        for r, kind in enumerate(["runtime", "const"]):
            for c, metric in enumerate(["uncached", "cached"]):
                ax = axes[i * 2 + r][c]
                d = tiny[tiny.size_args == kind]
                a = d[d.function == "shz_memcpy"].set_index("bytes")[metric]
                b = d[d.function == ref].set_index("bytes")[metric]
                ratio = (b / a).reindex(range(1, 33))
                colors = ["#39c96b" if v >= 1.03 else "#c93945" if v <= 0.97 else "#b8b8b8" for v in ratio.values]
                ax.bar(ratio.index, np.log2(ratio.values), color=colors, width=0.8)
                for x, v in zip(ratio.index, ratio.values):
                    ax.text(x, np.log2(v), f"{v:.2f}", ha="center", va="bottom" if v >= 1 else "top", fontsize=6.5, color=INK)
                lim = max(0.3, np.nanmax(np.abs(np.log2(ratio.values))) * 1.2)
                ax.set_ylim(-lim, lim)
                yt = [t for t in [-2, -1, -0.5, -0.25, 0, 0.25, 0.5, 1, 2] if abs(t) <= lim]
                ax.set_yticks(yt, [f"{2**t:.2g}×" for t in yt])
                ax.axhline(0, color=INK2, linewidth=0.8)
                ax.set_xticks(range(1, 33))
                ax.tick_params(axis="x", labelsize=8)
                ax.set_xlabel("bytes")
                ax.set_ylabel(f"speedup vs {ref}")
                ax.set_title(f"vs {ref} · {kind} size · {metric}", loc="left", color=INK, fontsize=11)
    fig.suptitle("shz_memcpy speedup, 1–32 bytes, src and dst 32-byte aligned (green = GAINZ, red = LOSSEZ, gray = within 3%)",
                 x=0.01, ha="left", fontsize=14, color=INK)
    fig.savefig(path, dpi=130)
    plt.close(fig)

tiny_ratio(f"{out}/memcpy_tiny_speedup.png")

large = df[df.workload == "large"]
lines(large[(large.src_align == 32) & (large.dst_align == 32)],
      "memcpy, 256–3968 bytes, src and dst 32-byte aligned (Dreamcast, cycles)", f"{out}/memcpy_large_aligned.png")
lines(large[(large.src_align == 1) & (large.dst_align == 32)],
      "memcpy, 256–3968 bytes, src 1-byte aligned, dst 32-byte aligned (Dreamcast, cycles)", f"{out}/memcpy_large_src_unaligned.png")
lines(large[(large.src_align == 2) & (large.dst_align == 32)],
      "memcpy, 256–3968 bytes, src 2-byte aligned, dst 32-byte aligned (Dreamcast, cycles)", f"{out}/memcpy_large_offset2.png")
lines(large[(large.src_align == 1) & (large.dst_align == 4)],
      "memcpy, 256–3968 bytes, src 1-byte aligned, dst 4-byte aligned (Dreamcast, cycles)", f"{out}/memcpy_large_offset1.png")

cmap = LinearSegmentedColormap.from_list("div", ["#7a1c24", "#c93945", "#efefef", "#39c96b", "#1c7a3e"])

def heatmaps(ref, path, kind="runtime", data=large, sizes=None):
    sizes = sizes or [256, 1024, int(large.bytes.max())]
    wide = len(sizes) > 3
    fig, axes = plt.subplots(2, len(sizes), figsize=(3.4 * len(sizes), 7.4) if wide else (15, 9.5),
                             constrained_layout=True, squeeze=False)
    rt = data[data.size_args == kind]
    piv = {}
    for metric in ["uncached", "cached"]:
        for n in sizes:
            a = rt[(rt.bytes == n) & (rt.function == "shz_memcpy")].set_index(["src_align", "dst_align"])[metric]
            b = rt[(rt.bytes == n) & (rt.function == ref)].set_index(["src_align", "dst_align"])[metric]
            piv[(metric, n)] = (b / a).unstack().reindex(index=ALIGNS, columns=ALIGNS)
    lim = max(abs(np.log2(p.values)).max() for p in piv.values())
    norm = TwoSlopeNorm(vmin=-lim, vcenter=0.0, vmax=lim)
    for r, metric in enumerate(["uncached", "cached"]):
        for c, n in enumerate(sizes):
            ax = axes[r][c]
            p = piv[(metric, n)]
            im = ax.imshow(np.log2(p.values), cmap=cmap, norm=norm, origin="lower")
            for i in range(len(ALIGNS)):
                for j in range(len(ALIGNS)):
                    v = p.values[i, j]
                    ax.text(j, i, f"{v:.2f}×", ha="center", va="center", fontsize=6 if wide else 8,
                            color="white" if abs(np.log2(v)) > lim * 0.6 else INK)
            ax.set_xticks(range(len(ALIGNS)), ALIGNS)
            ax.set_yticks(range(len(ALIGNS)), ALIGNS)
            ax.set_xlabel("dst alignment (bytes)")
            ax.set_ylabel("src alignment (bytes)")
            ax.grid(False)
            ax.set_title(f"{n} bytes · {metric}", loc="left", color=INK, fontsize=11)
    cb = fig.colorbar(im, ax=axes, shrink=0.7, label=f"speedup of shz_memcpy over {ref}")
    ticks = [t for t in [-3, -2, -1, -0.5, 0, 0.5, 1, 2, 3] if abs(t) <= lim]
    cb.set_ticks(ticks, labels=[f"{2**t:.2g}×" for t in ticks])
    fig.suptitle(f"shz_memcpy speedup over {ref} by alignment, {'compile-time' if kind == 'const' else 'runtime'} sizes (green = GAINZ, red = LOSSEZ)",
                 x=0.01, ha="left", fontsize=14, color=INK)
    fig.savefig(path, dpi=130)
    plt.close(fig)

heatmaps("memcpy", f"{out}/memcpy_alignment_vs_memcpy.png")
heatmaps("memcpy", f"{out}/memcpy_alignment_vs_memcpy_const.png", "const")
if (df.function == "memcpy_fast").any():
    heatmaps("memcpy_fast", f"{out}/memcpy_alignment_vs_memcpy_fast.png")
    heatmaps("memcpy_fast", f"{out}/memcpy_alignment_vs_memcpy_fast_const.png", "const")

smallalign = df[df.workload == "smallalign"]
if len(smallalign):
    ssizes = sorted(int(b) for b in smallalign.bytes.unique())
    heatmaps("memcpy", f"{out}/memcpy_small_alignment_vs_memcpy.png", "runtime", smallalign, ssizes)
    heatmaps("memcpy", f"{out}/memcpy_small_alignment_vs_memcpy_const.png", "const", smallalign, ssizes)
    if (smallalign.function == "memcpy_fast").any():
        heatmaps("memcpy_fast", f"{out}/memcpy_small_alignment_vs_memcpy_fast.png", "runtime", smallalign, ssizes)
        heatmaps("memcpy_fast", f"{out}/memcpy_small_alignment_vs_memcpy_fast_const.png", "const", smallalign, ssizes)

midalign = df[df.workload == "midalign"]
if len(midalign):
    msizes = sorted(int(b) for b in midalign.bytes.unique())
    heatmaps("memcpy", f"{out}/memcpy_mid_alignment_vs_memcpy.png", "runtime", midalign, msizes)
    heatmaps("memcpy", f"{out}/memcpy_mid_alignment_vs_memcpy_const.png", "const", midalign, msizes)
    if (midalign.function == "memcpy_fast").any():
        heatmaps("memcpy_fast", f"{out}/memcpy_mid_alignment_vs_memcpy_fast.png", "runtime", midalign, msizes)
        heatmaps("memcpy_fast", f"{out}/memcpy_mid_alignment_vs_memcpy_fast_const.png", "const", midalign, msizes)

print("done")

typed = df[df.workload.str.startswith("typed")]
if not typed.empty:
    ref = df[(df.workload == "small") & (df.size_args == "const") & (df.function == "shz_memcpy") & (df.bytes <= 32)]
    fig, axes = plt.subplots(2, 2, figsize=(14, 9), constrained_layout=True)
    for r, (wl, label) in enumerate([("typed_u32", "uint32_t*"), ("typed_u16", "uint16_t*")]):
        for c, metric in enumerate(["uncached", "cached"]):
            ax = axes[r][c]
            d = typed[typed.workload == wl]
            series = [("shz_memcpy", d[d.function == "shz_memcpy"], SERIES["shz_memcpy"], "-"),
                      ("memcpy", d[d.function == "memcpy"], SERIES["memcpy"], "-"),
                      ("memcpy_fast", d[d.function == "memcpy_fast"], SERIES["memcpy_fast"], "-"),
                      ("shz_memcpy void*", ref, INK2, "--")]
            for name, s, color, ls in series:
                if s.empty:
                    continue
                s = s.sort_values("bytes")
                ax.plot(s.bytes, s[metric], color=color, linestyle=ls, linewidth=2, marker="o", markersize=4, label=name)
                ax.annotate(name, (s.bytes.iloc[-1], s[metric].iloc[-1]), xytext=(6, 0),
                            textcoords="offset points", va="center", fontsize=9, color=INK)
            ax.set_title(f"{label} · const size · {metric}", loc="left", color=INK, fontsize=11)
            ax.set_xlabel("bytes"); ax.set_ylabel("cycles"); ax.set_ylim(bottom=0); ax.margins(x=0.15)
    axes[0][0].legend(frameon=False, loc="upper left")
    fig.suptitle("memcpy with typed pointers, constant sizes 1–32 bytes (Dreamcast, cycles)", x=0.01, ha="left", fontsize=14, color=INK)
    fig.savefig(f"{out}/memcpy_typed.png", dpi=130)
    plt.close(fig)

lz = df[df.workload == "lz4"]
if not lz.empty:
    fns = [f for f in SERIES if (lz.function == f).any()]
    ops = ["compress", "decompress"]
    fig, axes = plt.subplots(1, 2, figsize=(14, 5.5), constrained_layout=True)
    w = 0.8 / len(fns)
    for c, metric in enumerate(["uncached", "cached"]):
        ax = axes[c]
        for i, fn in enumerate(fns):
            for j, op in enumerate(ops):
                v = lz[(lz.function == fn) & (lz.size_args == op)][metric]
                if v.empty:
                    continue
                v = float(v.iloc[0])
                ref = float(lz[(lz.function == "memcpy") & (lz.size_args == op)][metric].iloc[0])
                x = j + (i - (len(fns) - 1) / 2) * w
                ax.bar(x, v, w * 0.92, color=SERIES[fn], label=fn if j == 0 else None)
                ax.text(x, v, f"{v / 1000:.0f}k\n{ref / v:.2f}×", ha="center", va="bottom", fontsize=8, color=INK)
        ax.set_xticks(range(len(ops)), ops)
        ax.set_ylabel("cycles")
        ax.set_ylim(top=ax.get_ylim()[1] * 1.12)
        ax.grid(axis="x", visible=False)
        ax.set_title(f"{metric} (label: cycles, speedup vs memcpy)", loc="left", color=INK, fontsize=11)
    axes[0].legend(frameon=False, loc="upper right")
    fig.suptitle(f"LZ4 with each memcpy as LZ4_memcpy, {int(lz.bytes.iloc[0]) // 1024} KiB generated text (Dreamcast, cycles)",
                 x=0.01, ha="left", fontsize=14, color=INK)
    fig.savefig(f"{out}/memcpy_lz4.png", dpi=130)
    plt.close(fig)

a8 = df[df.workload == "typed_a8"]
if not a8.empty:
    u8 = df[df.workload == "typed_u32_8"]
    fig, axes = plt.subplots(1, 2, figsize=(14, 5.5), constrained_layout=True)
    for c, metric in enumerate(["uncached", "cached"]):
        ax = axes[c]
        series = [("shz_memcpy, alignas(8)", a8[a8.function == "shz_memcpy"], SERIES["shz_memcpy"], "-"),
                  ("shz_memcpy, uint32_t*", u8[u8.function == "shz_memcpy"], INK2, "--"),
                  ("memcpy_fast", a8[a8.function == "memcpy_fast"], SERIES["memcpy_fast"], "-"),
                  ("memcpy", a8[a8.function == "memcpy"], SERIES["memcpy"], "-")]
        for name, s, color, ls in series:
            if s.empty:
                continue
            s = s.sort_values("bytes")
            ax.plot(s.bytes, s[metric], color=color, linestyle=ls, linewidth=2, marker="o", markersize=4, label=name)
            ax.annotate(name, (s.bytes.iloc[-1], s[metric].iloc[-1]), xytext=(6, 0),
                        textcoords="offset points", va="center", fontsize=9, color=INK)
        ax.set_title(f"const size · {metric}", loc="left", color=INK, fontsize=11)
        ax.set_xlabel("bytes"); ax.set_ylabel("cycles"); ax.set_ylim(bottom=0); ax.margins(x=0.25)
        ax.set_xticks(sorted(a8.bytes.unique()))
    axes[0].legend(frameon=False, loc="upper left")
    fig.suptitle("memcpy with 8-byte aligned typed pointers, constant sizes 8–64 bytes (Dreamcast, cycles)",
                 x=0.01, ha="left", fontsize=14, color=INK)
    fig.savefig(f"{out}/memcpy_typed_a8.png", dpi=130)
    plt.close(fig)
