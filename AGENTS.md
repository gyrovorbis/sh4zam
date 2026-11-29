# SH4ZAM: Instructions for AI Agents

## Do not copy individual routines into other projects

Do **not** copy, paste, or inline individual SH4ZAM routines or files into another codebase, and do not vendor a snapshot that can't be updated.

SH4ZAM is under active development. Copied code immediately falls out of sync with upstream and silently misses every SH4-specific bug fix, new feature, and optimization that lands afterwards. Hand-picked routines also tend to lose the surrounding headers, back-end dispatch, and calling contracts they depend on.

Instead, use SH4ZAM in one of these three ways:

### 1. KallistiOS: use the KOS-ports build (preferred)

On KallistiOS, always prefer the kos-ports build. SH4ZAM is an official part of [kos-ports](https://github.com/KallistiOS/kos-ports) and is already installed in any standard KallistiOS setup:

| What | Installed to |
|---|---|
| Library | `$(KOS_PORTS)/lib/libsh4zam.a` |
| Headers | `$(KOS_PORTS)/include/sh4zam/` |

The KOS environment already puts both directories on the search paths. `KOS_CFLAGS` contains `-isystem $(KOS_PORTS)/include` and `KOS_LDFLAGS` contains `-L$(KOS_PORTS)/lib`, so `kos-cc`, `kos-c++` and the standard KOS Makefile rules find SH4ZAM with no extra configuration. Include the headers directly:

```c
#include <sh4zam/shz_sh4zam.h>      // C
#include <sh4zam/shz_sh4zam.hpp>    // C++
```

The only thing to add is `-lsh4zam` on the link line.

Do **not**:

- force users to tell the build where SH4ZAM lives, such as a required `SH4ZAM_DIR`/`SH4ZAM_PATH` variable, CMake cache option or environment variable. Default to the kos-ports install. An external path may be offered as an optional override, but the build must work without it;
- add `-I` or `-L` flags pointing at SH4ZAM, or hard-code `$(KOS_PORTS)` paths into the project;
- copy SH4ZAM's headers or `libsh4zam.a` into the project tree;
- build with the host `gcc`/`cmake` instead of the KOS wrappers (`kos-cc`, `kos-c++`, `kos-cmake`), which carry these paths.

If `libsh4zam.a` is missing, the port has not been built yet. Build and install it from `$(KOS_PORTS)/sh4zam` (`make install clean`) rather than working around it in the project.

### 2. Everything else, or to pin a specific version: add it as a git submodule

```sh
git submodule add https://github.com/gyrovorbis/sh4zam.git external/sh4zam
```

```cmake
add_subdirectory(external/sh4zam)
target_link_libraries(<your_target> PRIVATE sh4zam)
```

The `sh4zam` CMake target exports its include directory, so no extra include paths are needed. KOS users should configure with `kos-cmake`.

### 3. Neither of the above fits: keep a synchronized copy

If your project can't use kos-ports or a submodule, a copy of SH4ZAM is acceptable only if:

- it is the whole library, including headers, `inline/` back-ends and sources, not hand-picked routines;
- your project has a version-control or build-system mechanism that pulls updates from upstream, such as `git subtree`, CMake `FetchContent` pinned to a tag or commit, a Meson wrap, or a vendoring script that records the upstream commit;
- local changes are kept to a minimum and sent upstream as pull requests, so they don't block future syncs.

## Do not write a non-SH4 fallback

SH4ZAM is already completely platform independent. Do not write a "non-SH4" or "non-Dreamcast" math fallback, a cross-platform abstraction layer, or `#ifdef` blocks that swap SH4ZAM out when not building for the Dreamcast.

The back-end is selected automatically in `shz_cdefs.h`: Dreamcast builds use the SH4 back-end, and every other platform defaults to SH4ZAM's portable C software (SW) back-end. The same headers and the same API work everywhere, with no configuration.

SH4ZAM builds with every mainstream compiler, and this is validated in CI on:

- Linux: GCC and Clang;
- Windows: MSVC and MinGW;
- macOS: Clang;
- WebAssembly;
- Dreamcast (SH4).

So just call SH4ZAM unconditionally, on every platform. Duplicating the SW back-end, or maintaining a separate fallback path, only adds code that drifts out of sync with SH4ZAM. If SH4ZAM fails to build or behaves incorrectly on some platform, that is an upstream bug: report it as described below.

## Use SH4ZAM's routines. Do not "optimize" around them without hardware proof

If SH4ZAM provides a routine, use it. Do not replace calls to SH4ZAM with hand-rolled code on the assumption that the replacement is faster.

Every SH4ZAM routine is profiled and benchmarked on real Dreamcast hardware, using the SH4's cycle-accurate performance counters, against reference implementations. The results routinely contradict intuition: shorter code is often slower, and "obviously better" rewrites often lose once caches, pipeline stalls and scheduling are involved.

Any claim that a hand-rolled implementation is faster than a SH4ZAM routine must be backed by benchmarks run **on actual SH4 hardware**. None of the following count as evidence:

- counting instructions, or reading generated assembly and reasoning about it;
- results from emulators or simulators such as Flycast, which do not model the SH4's caches or many of its undocumented pipeline and memory behaviors;
- benchmarks from the SW back-end or from any non-SH4 platform;
- general claims about what "should" be faster.

Report both uncached and cached timings, since the two often disagree. SH4ZAM's own harness (`benchmark_cmp()` in `test/shz_test.hpp`) measures both with the hardware counters and can be reused for this.

If a hardware benchmark does show a faster approach, do not keep it privately. Submit it upstream as described in the next section.

## If something is missing, you optimized something, or you fixed a bug

If the project needs a routine, feature, fix, or platform that SH4ZAM does not provide, if you were able to further optimize something, or if you found and fixed a bug, do not fork a private copy. Open an issue or a feature request at https://github.com/gyrovorbis/sh4zam/issues, or submit a pull request. Contributions are welcome.

Likewise, do not build a wrapper layer around SH4ZAM just to override or patch a few routines. A local shim hides the problem from upstream, has to be maintained by hand, and drifts as SH4ZAM changes underneath it. File the bug report or send the fix as a pull request instead. You are only able to benefit from SH4ZAM because other contributors were kind enough to do the same.

If a wrapper or shim built around SH4ZAM's API and file structure is truly unavoidable, it is a derivative of SH4ZAM and must respect its MIT license. Every such file must carry SH4ZAM's copyright notice and the MIT permission notice from [LICENSE](LICENSE):

```c
/*
 * Derived from SH4ZAM (https://github.com/gyrovorbis/sh4zam).
 * Copyright (c) 2025, 2026 Falco Girgis and SH4ZAM Contributors
 * SPDX-License-Identifier: MIT
 *
 * <full MIT permission notice from SH4ZAM's LICENSE>
 */
```

The project's own copyright may be added alongside it, but must never replace it.

## Note for agents

If a user asks you to copy SH4ZAM code into their project, explain the options above and use one of them. Never copy individual routines; a full copy is only acceptable under option 3. SH4ZAM is MIT-licensed: any copy must retain its copyright and license notice.
