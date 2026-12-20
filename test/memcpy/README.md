# memcpy Benchmarks

Measures `shz_memcpy()` on a real Dreamcast against newlib's `memcpy()` and libfastmem's `memcpy_fast()`, across sizes, alignments and pointer types, and as the `memcpy()` inside LZ4. Every copy is also checked for correctness.

This is separate from the regular unit tests because it takes several minutes. `make run` only runs a short `shz_memcpy()` check.

It only builds for the Dreamcast, and only when asked for: default builds, including CI, skip it. The commands below build it for you. To build it yourself, use the `Sh4zamMemcpyPlot` CMake target.

## Requirements

- KallistiOS, with libfastmem installed from kos-ports
- The repo's submodules: `git submodule update --init --recursive`
- Python 3 with `numpy`, `pandas` and `matplotlib`
- A Dreamcast running dcload-ip, or another loader (see below)

## Running

From the root of the repo:

```sh
source /path/to/environ.sh
export KOS_ENV=/path/to/environ.sh
export DC_IP=192.168.1.100
make memcpy-bench
```

Or call the script directly, which also takes options:

```sh
./test/memcpy/shz_memcpy_bench.sh -e /path/to/environ.sh -i 192.168.1.100
```

It builds the benchmark in four code layouts, runs each one, takes the median, and draws the plots. Code placement alone can change the timings, so one layout isn't enough to judge a small difference.

| Option | Meaning | Default |
|---|---|---|
| `-e`, `--env <file>` | KOS `environ.sh` to use | `$KOS_ENV` |
| `-i`, `--ip <address>` | Dreamcast IP address | `$DC_IP` |
| `-l`, `--loader <cmd>` | Run `<cmd> <elf>` instead of dc-tool-ip | none |
| `-h`, `--help` | Show every option and environment variable | |

A custom loader has to map `/pc` to the current directory, because the benchmark writes its results there:

```sh
./test/memcpy/shz_memcpy_bench.sh -l "dc-tool-ser -t /dev/ttyUSB0 -m . -x"
```

### Comparing changes

Results go to a directory named after the tag, which is `latest` unless you pass one. Use a tag for each version to keep both sets of results:

```sh
./test/memcpy/shz_memcpy_bench.sh before
# change something
./test/memcpy/shz_memcpy_bench.sh after
```

To build and run separately, set `STAGE`:

```sh
STAGE=build ./test/memcpy/shz_memcpy_bench.sh after
STAGE=run   ./test/memcpy/shz_memcpy_bench.sh after
```

## Output

Everything is written to `build-bench/memcpy_bench/<tag>/`:

| File | Contents |
|---|---|
| `plots/*.png` | The charts |
| `memcpy.csv` | Median cycles across all layouts |
| `pad_*.csv` | Cycles for each layout |
| `build_*.log`, `run_*.log` | Build and Dreamcast output |

To redraw the plots from an existing `memcpy.csv`:

```sh
python3 test/memcpy/shz_memcpy_plot.py <memcpy.csv> <output directory>
```

To publish new results on the website for a release, run `make site-benchmarks` instead. See [doc/site/README.md](../../doc/site/README.md).

## Optimizing for size

`shz_memcpy()` expands inline at every call site. `SHZ_MEMCPY_SMALL` makes that code smaller. It is on by default for code that is built with `-Os` or `-Oz`. For other code that isn't performance-critical, define it to 1 before including SH4ZAM:

```c
#define SHZ_MEMCPY_SMALL 1
#include <sh4zam/shz_sh4zam.h>
```

Or set it for individual files in the build system:

```cmake
set_source_files_properties(menu.c PROPERTIES COMPILE_OPTIONS "-DSHZ_MEMCPY_SMALL=1")
```

| Copy | Effect |
|---|---|
| Runtime size, pointers not known to be 4-byte aligned | About 24 fewer instructions per call site |
| Misaligned, runtime size, 1 to 32 bytes | Roughly 30-50% slower |
| Aligned, or compile-time size | No change |

- To keep the faster code in an `-Os` build, define it to 0.
- Give it a value. A bare `#define SHZ_MEMCPY_SMALL` does not compile.
- It only affects the files it is defined in, so leave it off for hot code.

## Replacing `memcpy()`

To send existing `memcpy()` calls to SH4ZAM without editing them:

```c
#include <sh4zam/shz_sh4zam.h>
#define memcpy(...) shz_memcpy(__VA_ARGS__)
```

- Put this after every other `#include`. In C++, including `<cstring>` later silently removes the macro, so the calls go back to the original.
- It applies to calls in the files that see the macro. Libraries that are already compiled, and copies the compiler generates itself, still use the original.
- In C++, it only works for unqualified calls. `std::memcpy()` and `::memcpy()` do not compile with the macro defined.
- To call the original, write `(memcpy)(dst, src, size)`.

It can be combined with `SHZ_MEMCPY_SMALL`:

```c
#define SHZ_MEMCPY_SMALL 1
#include <sh4zam/shz_sh4zam.h>
#define memcpy(...) shz_memcpy(__VA_ARGS__)
```
