# memset Benchmarks

Measures `shz_memset()` on a real Dreamcast against newlib's `memset()` and libfastmem's `memset_fast()`, across sizes, alignments and pointer types, with both the size and the value known at compile time or only at run time. Every fill is also checked for correctness.

This is separate from the regular unit tests because it takes several minutes.

It only builds for the Dreamcast, and only when asked for: default builds, including CI, skip it. The commands below build it for you. To build it yourself, use the `Sh4zamMemsetPlot` CMake target.

## Running

From the root of the repo:

```sh
export KOS_ENV=/path/to/environ.sh
export DC_IP=192.168.1.100
make memset-bench
```

Or call the script directly:

```sh
./test/memset/shz_memset_bench.sh -e /path/to/environ.sh -i 192.168.1.100 [tag]
```

It works the same way as the memcpy benchmark, with the same requirements and options. See [test/memcpy/README.md](../memcpy/README.md), or pass `--help`.

Building all four code layouts at once needs a lot of memory. If it runs out, lower the number of compile jobs, for example `JOBS=8`.

## What it measures

| Workload | Sizes | Destination |
|---|---|---|
| `small` | Every size from 1 to 256 bytes | `void*`, 32-byte aligned |
| `align` | 16 sizes from 4 to 4096 bytes | `void*`, 8 offsets into a cache line |
| `large` | 256 to 8192 bytes | `void*`, 0, 1 and 4 bytes past a cache line |
| `typed_*` | 1 to 64 bytes | `uint16_t*`, `uint32_t*` and an 8-byte aligned type |

Each one runs with all four combinations of compile-time and runtime size and value. The compile-time value is 0.

To publish new results on the website for a release, run `make site-benchmarks` instead. See [doc/site/README.md](../../doc/site/README.md).

## Optimizing for size

`shz_memset()` expands inline at every call site. `SHZ_MEMSET_SMALL` makes that code smaller. It is on by default for code that is built with `-Os` or `-Oz`. For other code that isn't performance-critical, define it to 1 before including SH4ZAM:

```c
#define SHZ_MEMSET_SMALL 1
#include <sh4zam/shz_sh4zam.h>
```

Code added per call at `-O2`:

| Fill | Normal | Small |
|---|---|---|
| Runtime size, `void*` | 148 bytes | 12 bytes |
| Runtime size, `uint32_t*` | 88 bytes | 12 bytes |
| Compile-time size, 33 to 95 bytes, `void*` | 88-100 bytes | 12 bytes |
| Compile-time size, up to 32 bytes, or 96 and up | No change | No change |

Cycles with the destination in cache, for a runtime size:

| Bytes | `void*`, normal | `void*`, small | `uint32_t*`, normal | `uint32_t*`, small |
|---|---|---|---|---|
| 4 | 27 | 39 | 29 | 39 |
| 16 | 45 | 52 | 34 | 52 |
| 64 | 63 | 70 | 52 | 70 |
| 256 | 117 | 120 | | |

- To keep the faster code in an `-Os` build, define it to 0.
- Give it a value. A bare `#define SHZ_MEMSET_SMALL` does not compile.
- It only affects the files it is defined in, so leave it off for hot code.
- It is separate from `SHZ_MEMCPY_SMALL` and `SHZ_MEMMOVE_SMALL`, which only affect `shz_memcpy()` and `shz_memmove()`.

## Output

Everything is written to `build-bench/memset_bench/<tag>/`, where the tag is `latest` unless you pass one:

| File | Contents |
|---|---|
| `plots/memset_tiny.png`, `memset_small.png`, `memset_large_*.png` | Cycles by size |
| `plots/memset_tiny_speedup_vs_*.png` | Speedup for every size from 1 to 32 bytes |
| `plots/memset_alignment_vs_*.png` | Heatmaps of speedup by size and offset |
| `plots/memset_typed_vs_*.png` | Heatmaps of speedup by size and pointer type |
| `plots/memset_typed_runtime.png`, `memset_typed_const.png` | Cycles by size for each pointer type |
| `plots/summary.csv` | Average speedup by size range and alignment |
| `memset.csv` | Median cycles across all layouts |
| `pad_*.csv` | Cycles for each layout |

To redraw the plots from an existing `memset.csv`:

```sh
python3 test/memset/shz_memset_plot.py <memset.csv> <output directory>
```
