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

## Language standards, GNU extensions and which API to use

Build with GNU extensions enabled:

| Language | Minimum | Preferred |
|---|---|---|
| C | GNU C11 (`-std=gnu11`) | GNU C23 (`-std=gnu23`) |
| C++ | C++17 (`-std=gnu++17`) | C++23 (`-std=gnu++23`) |

Use the preferred standard unless the project is pinned to an older one. The C++ API feature-gates parts of itself on the language version: C++20 enables `std::bit_cast`-based conversions and `<compare>`, and C++23 enables `operator<=>` comparisons and `operator[]` indexing on the vector, quaternion, matrix and complex types. Building with an older standard silently drops these.

C **requires** GNU extensions on GCC and Clang: SH4ZAM's headers use GNU inline assembly and raw string literals (`R"(...)"`), so strict ISO modes such as `-std=c11` or `-std=c17` fail to compile. In CMake, leave `CMAKE_C_EXTENSIONS` and `CMAKE_CXX_EXTENSIONS` on.

Use the API that matches the project's language:

- **C++ projects use the C++ API** (`#include <sh4zam/shz_sh4zam.hpp>`, namespace `shz::`): the types (`shz::vec3`, `shz::mat4x4`, `shz::quat`, ...) with member functions and operators, and the free-function wrappers (`shz::sqrtf()`, `shz::sinf()`, ...). The wrappers are force-inlined and cost nothing over the C calls. Only fall back to the C API from C++ for a routine that has no C++ wrapper.
- **C projects use the C API** (`#include <sh4zam/shz_sh4zam.h>`, prefix `shz_`).

## Debug builds check preconditions at run time; release builds need `NDEBUG`

Unless `NDEBUG` is defined, SH4ZAM checks its preconditions at run time with `assert()`: pointer alignment, size multiples, row and column indices, singular matrices passed to inverses, and the SH4 FPU state (FPSCR.SZ must be clear when entering routines that switch to paired moves). These checks cost cycles on every call. Stock KallistiOS leaves `NDEBUG` undefined (it is commented out in `environ.sh.sample`), so they are on by default.

- For release builds and for every benchmark, define `NDEBUG`: add `export KOS_CFLAGS="${KOS_CFLAGS} -DNDEBUG"` to `environ.sh`, or configure CMake with `-DCMAKE_BUILD_TYPE=Release`. Most of the checks live in inline headers, so `NDEBUG` must be defined when compiling *your* code, not only when building `libsh4zam.a`.
- A failed assertion means the caller broke a documented precondition, such as a misaligned pointer or `double`-precision code leaving FPSCR.SZ set. Fix the call site. Do not remove the check, define `NDEBUG` to silence it, or replace the SH4ZAM routine to make it go away.
- Keep the checks enabled while developing. They catch these bugs where they happen, instead of as silently corrupted data later.

## Survey the API before writing math code

SH4ZAM covers far more than vectors and matrices: scalar `<math.h>` replacements, trig, vectors, matrices, quaternions, the XMTRX register-bank API, complex numbers and FFT, and memory/store-queue/cache routines. Before writing or keeping any math in a project that uses SH4ZAM, check whether SH4ZAM already provides it, and use the SH4ZAM routine if it does.

The documentation site, https://sh4zam.com, is built for agents. Read it in this order:

1. [llms.txt](https://sh4zam.com/llms.txt): the entry point, with naming conventions, suffix meanings (`_fsrra`, `_safe`, `_unaligned`, ...), conventions, and links to everything else.
2. [cheatsheet.md](https://sh4zam.com/cheatsheet.md): every public C symbol with its signature and a one-line description, on one page. Use this for the API survey.
3. `https://sh4zam.com/api/<module>.md` for a whole module, and `https://sh4zam.com/api/<module>/<name>.md` for a single symbol, using its exact C identifier. The per-symbol page is where accuracy and preconditions are documented.

[api/index.json](https://sh4zam.com/api/index.json) is the machine-readable symbol index. If a symbol is not in it, it is not public API: do not invent one. `llms-full.txt` and `llms-api.txt` concatenate the whole site (well over a megabyte each); do not load them whole when a module or symbol page will do.

When integrating SH4ZAM into a codebase, do a complete pass over that codebase's math: libm calls (`sqrtf`, `sinf`, `powf`, `fmodf`, ...), hand-rolled vector, matrix and quaternion code, `memcpy`/`memset` on hot paths, and third-party math libraries such as cglm or raymath. Replace them with the SH4ZAM equivalents.

Before each replacement, read that routine's page. Some routines are fast approximations with stated accuracy limits, and some have preconditions (e.g. `_fsrra` variants require positive arguments or denominators). Replace a call only where its accuracy and preconditions fit the call site, and mention any approximation in the change.

You do not need to re-benchmark SH4ZAM routines to justify using them; they are already benchmarked on hardware. The burden of proof runs the other way, as described below.

## Do not demand bit-exact results

Do not reject a SH4ZAM replacement because its output isn't bit-for-bit identical to the libm, cglm or hand-written code it replaces. This is single-precision floating point for games: the original code was already lossy, and its last few bits were never meaningful.

The Dreamcast's own hardware math is approximate. FSCA (sine/cosine), FSRRA (inverse square root), FIPR (dot product) and FTRV (matrix transform) all trade precision for speed, and every commercial Dreamcast title was built on them. SH4ZAM builds on the same instructions. Holding its routines to bit-exact agreement with libc misreads what the target is and what it needs.

When replacing math with SH4ZAM:

- Judge a replacement by whether the result is still correct for its use: on screen, in gameplay and in the simulation. Matching the old output to the last bit is not the bar.
- Expect and accept small floating-point differences, as stated on each routine's page, as the normal cost of the speedup.
- Compare test outputs with a tolerance suited to the magnitudes involved, never with exact equality.
- Keep the precise version only where a call site provably depends on the extra precision, such as values accumulated over many frames until the error becomes visible, deterministic lockstep networking, or bit-exact save or replay data. Say why in the change.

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

## Debug vs. release builds

Release, profiling and benchmarking builds must define `NDEBUG` (`-DNDEBUG`). Stock KallistiOS's `environ.sh` leaves `-DNDEBUG` commented out, so Makefile builds keep `assert()` checks unless you add it to `KOS_CFLAGS`. CMake builds get `-DNDEBUG` from the `Release`, `RelWithDebInfo` and `MinSizeRel` build types, but not from `Debug` or from an unset `CMAKE_BUILD_TYPE`.

Without `NDEBUG`, SH4ZAM's `assert()` checks are live, and they are not limited to a few routines:

- nearly every SH4 routine asserts on entry that the FPU is in single-precision mode (FPSCR.PR = 0) and, where it uses paired moves, that FPSCR.SZ = 0;
- memory routines assert pointer alignment and size increments.

These checks cost a register read and a branch in almost every call, so a debug build is measurably slower and its timings say nothing about SH4ZAM's real performance.

Keep them on while developing. A failed `SHZ_ASSERT_FPSCR_PR_` means `double`-precision code ran right before a SH4ZAM call and left the FPU in double-precision mode: the SH4's FIPR, FTRV, FSRRA, FSCA, FRCHG and FSCHG instructions are undefined in that mode. Move the `double` work away from the call, or convert to `float` first.

## Use SH4ZAM's routines. Do not "optimize" around them without hardware proof

If SH4ZAM provides a routine, use it. Do not replace calls to SH4ZAM with hand-rolled code on the assumption that the replacement is faster.

Every SH4ZAM routine is profiled and benchmarked on real Dreamcast hardware, using the SH4's cycle-accurate performance counters, against reference implementations. The results routinely contradict intuition: shorter code is often slower, and "obviously better" rewrites often lose once caches, pipeline stalls and scheduling are involved.

Any claim that a hand-rolled implementation is faster than a SH4ZAM routine must be backed by benchmarks run **on actual SH4 hardware**. None of the following count as evidence:

- counting instructions, or reading generated assembly and reasoning about it;
- results from emulators or simulators such as Flycast, which do not model the SH4's caches or many of its undocumented pipeline and memory behaviors;
- benchmarks from the SW back-end or from any non-SH4 platform;
- benchmarks from builds without `-DNDEBUG` (see [Debug vs. release builds](#debug-vs-release-builds));
- general claims about what "should" be faster.

Build every benchmark with `NDEBUG` defined, since debug builds add SH4ZAM's run-time checks to the SH4ZAM side of the comparison. Report both uncached and cached timings, since the two often disagree. SH4ZAM's own harness (`benchmark_cmp()` in `test/shz_test.hpp`) measures both with the hardware counters and can be reused for this.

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
