# memmove Benchmarks

Measures `shz_memmove()` on a real Dreamcast against newlib's `memmove()` and libfastmem's `memmove_fast()`, across sizes, alignments and distances between the two buffers, in both directions. Every move is also checked for correctness.

This is separate from the regular unit tests because it takes several minutes.

It only builds for the Dreamcast, and only when asked for: default builds, including CI, skip it. The commands below build it for you. To build it yourself, use the `Sh4zamMemmovePlot` CMake target.

## Running

From the root of the repo:

```sh
export KOS_ENV=/path/to/environ.sh
export DC_IP=192.168.1.100
make memmove-bench
```

Or call the script directly:

```sh
./test/memmove/shz_memmove_bench.sh -e /path/to/environ.sh -i 192.168.1.100 [tag]
```

It works the same way as the memcpy benchmark, with the same requirements and options. See [test/memcpy/README.md](../memcpy/README.md), or pass `--help`.

## What it measures

The distance is `dst - src`. Buffers overlap when it is smaller than the size, and a positive distance means the copy has to run backward.

| Workload | Sizes | Distance | Source |
|---|---|---|---|
| `small` | Every size from 1 to 256 bytes | ±1, ±2, ±4 and ±4224 | 32-byte aligned |
| `large` | 128 to 4096 bytes | ±1, ±2, ±4 and ±4224 | 32-byte aligned |
| `shift` | 13 sizes from 8 to 4096 bytes | 11 distances from 1 to 4224, both ways | 32-byte aligned |
| `align` | 13 sizes from 8 to 4096 bytes | ±32 | 8 offsets into a cache line |
| `const` | 13 sizes from 8 to 4096 bytes, known at compile time | ±1, ±2, ±4 and ±4224 | 32-byte aligned |

A distance of 4224 is larger than every size, so those buffers never overlap.

To publish new results on the website for a release, run `make site-benchmarks` instead. See [doc/site/README.md](../../doc/site/README.md).

## Optimizing for size

`shz_memmove()` with a compile-time size checks for overlap and expands the non-overlapping copy inline at every call site. `SHZ_MEMMOVE_SMALL` turns that into a single function call. It is on by default for code that is built with `-Os` or `-Oz`. For other code that isn't performance-critical, define it to 1 before including SH4ZAM:

```c
#define SHZ_MEMMOVE_SMALL 1
#include <sh4zam/shz_sh4zam.h>
```

Size of a function that only does one move, at `-O3`:

| Move | Normal | Small |
|---|---|---|
| 8 bytes, `void*` | 148 bytes | 12 bytes |
| 64 bytes, `void*` | 120 bytes | 12 bytes |
| 8 bytes, `int*` | 48 bytes | 12 bytes |
| 64 bytes, `int*` | 104 bytes | 12 bytes |
| Runtime size | No change | No change |

- To keep the inline code in an `-Os` build, define it to 0.
- Give it a value. A bare `#define SHZ_MEMMOVE_SMALL` does not compile.
- It only affects the files it is defined in, so leave it off for hot code.

## Output

Everything is written to `build-bench/memmove_bench/<tag>/`, where the tag is `latest` unless you pass one:

| File | Contents |
|---|---|
| `plots/memmove_small_*.png`, `memmove_large_*.png` | Cycles by size, with one file for each distance and one panel for each direction |
| `plots/memmove_distance_vs_*.png` | Heatmaps of speedup by size and distance |
| `plots/memmove_alignment_vs_*.png` | Heatmaps of speedup by size and source offset |
| `plots/memmove_const_vs_*.png` | Heatmaps of speedup by compile-time size and distance |
| `plots/summary.csv` | Average speedup by overlap, direction, relative alignment and size range |
| `memmove.csv` | Median uncached and best cached cycles across all layouts |
| `pad_*.csv` | Cycles for each layout |

To redraw the plots from an existing `memmove.csv`:

```sh
python3 test/memmove/shz_memmove_plot.py <memmove.csv> <output directory>
```
