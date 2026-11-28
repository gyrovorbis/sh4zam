---
title: Install for Intuition Engine IE64
description: Build, check and install SH4ZAM for the Intuition Engine's IE64 CPU with the Intuition Engine Host SDK, and what differs on that target
---

SH4ZAM builds for the Intuition Engine's IE64 CPU as a freestanding C23 library on the software back-end. `Makefile.ie64` drives the C toolchain in the Intuition Engine Host SDK: the `ie64-cproc` driver for `ie64-unknown-none`, built on cproc, QBE and Picolibc.

## Requirements

SH4ZAM needs the Intuition Engine Host SDK 1.0.16 or later, from [intuitionengine.io](https://intuitionengine.io). Later releases improve the engine's performance, so use the newest one. On Linux, `sh test/ie64/fetch_sdk.sh DIR` downloads 1.0.16, checks its SHA-256, unpacks it under `DIR` and prints the SDK directory; it needs `curl`, `sha256sum`, `mktemp` and `xz`. Every package includes `bin/ie_headless` (`bin/ie_headless.exe` on Windows), a JIT-capable headless Intuition Engine, which `check` and `jit-smoke` use to run the test images. It is proprietary: its licence is in `bin/ie_headless.LICENSE.txt`, and `bin/ie_headless.PERMISSIONS.txt` permits SH4ZAM contributors and SH4ZAM's continuous integration to use it to build and test SH4ZAM.

The build has been tested on Linux, where the Host SDK's tools need glibc 2.38 or later. It needs GNU Make 4.3 or later, a POSIX shell and utilities, coreutils `realpath`, and `install` for the `install` goal. `check` also needs Python 3.8 or later and binutils `objcopy`, and `check` and `jit-smoke` need coreutils `timeout` and `mktemp`.

## Build and install

Set `IE64_SDK` to the extracted SDK directory and `IE64_ENGINE` to its headless engine, then run these from the repo root:

```sh
export IE64_SDK=/path/to/ie64-sdk
export IE64_ENGINE="$IE64_SDK/bin/ie_headless"
PREFIX="$HOME/.local/ie64"

make -f Makefile.ie64 all
make -f Makefile.ie64 check
make -f Makefile.ie64 install PREFIX="$PREFIX"
make -f Makefile.ie64 clean
```

`all` builds `libsh4zam.a`. `install` copies the archive, the supported C headers and the MIT licence under `PREFIX`, and `DESTDIR` prepends a staging directory. `PREFIX` has no default, so a plain `make install` cannot overwrite a host copy of SH4ZAM in `/usr/local`; use a prefix kept for IE64, such as `$HOME/.local/ie64`. `clean` removes the build directory; run it on its own, not with other goals.

`check` does three things:

- It runs the version checks and the numerical, ABI and alignment fixtures in `test/ie64/fixtures`, each with the JIT and with the interpreter, and runs `jit-smoke`, so it fails if the engine cannot use the JIT on the host.
- It checks image sizes: an empty program that includes the umbrella header must be the same size as an empty program, and a consumer of two translation units must fit the `baremetal-low` layout.
- It scans the archive, the version check images and the fixture images for FIPR and FTRV, and for the FP extension's FRSQRT, FMIN, FMAX and FSINCOS. When the compiler flags leave a group out, none of them may contain its instructions. When the flags select a group, each of its instructions must appear, and the archive must contain FTRV for the first group and FRSQRT and FSINCOS for the second.

`jit-smoke` runs the version check under IEScript and requires native JIT execution, which on x86-64 needs SSE4.1.

## Options

- `OPT` sets the optimisation level (default `-O2`).
- `EXTRA_CFLAGS` adds compiler options for the library and the tests.
- `LIB_CPPFLAGS` and `TEST_CPPFLAGS` set the preprocessor flags of the library and of the tests.
- `BUILD` on the command line selects the build directory (default `build-ie64`), which `clean` removes. It must be new or empty on first use, and must not be a symbolic link, contain a `..` component, lie inside `IE64_SDK` or contain it. An exported `BUILD` is ignored, even under `make -e`.

Changing any flag, or any file in the SDK, rebuilds the objects.

## Using the library

This program scales a vector and normalises the result:

```c
#include <sh4zam/shz_sh4zam.h>

int main(void) {
    const float values[4] = {1.0f, 2.0f, 3.0f, 0.0f};
    shz_vec4_t vector = shz_vec4_init(values[0], values[1], values[2], values[3]);
    shz_mat4x4_t transform;

    shz_mat4x4_init_scale(&transform, 2.0f, 3.0f, 4.0f);
    shz_vec4_t transformed = shz_mat4x4_transform_vec4(&transform, vector);
    shz_vec4_t normalised = shz_vec4_normalize(transformed);

    return normalised.x > 0.0f ? 0 : 1;
}
```

Save it as `example.c`, then compile and link it against the installed library:

```sh
"$IE64_SDK/bin/ie64-cproc" -std=c23 -I"$PREFIX/include" -O2 example.c \
    -L"$PREFIX/lib" -lsh4zam -o example.ie64
```

The software back-end supports version queries, scalar maths, trigonometry, vectors (including the C type-generic forms), matrices, quaternions, software XMTRX emulation, complex maths and FFT.

These parts of the API are unavailable on IE64:

- `shz_mem.h`, the memory routines;
- the C++ wrappers, because cproc compiles only C;
- the `shz_vec*_deref`, `shz_quat_deref`, `shz_quat_load_*` and `shz_quat_store_*` adapters, `SHZ_DEFINE_ALIASING_STRUCT` and the `shz_alias_*` types, all of which need the `may_alias` attribute.

Load four floats with `shz_vec4_init()` instead, as the example does, or with `shz_quat_init()` for a quaternion.

Thread-local storage is disabled and the SDK's C library is single-threaded, so XMTRX emulation uses one global state: an interrupt handler that uses XMTRX must save and restore it. `shz_mat4x4_mult` and `shz_mat4x4_apply` multiply in memory on IE64 and leave XMTRX unchanged, where other targets clobber it. Their `_unaligned` forms still clobber it.

Public value types have natural 4-byte alignment. The 8-byte alignment that `shz_mat4x4_t`, `shz_mat2x2_t` and the FFT buffer need elsewhere does not apply.

## FIPR and FTRV

The library can use the IE64 FIPR and FTRV vector instructions. `-mfpvec` selects them and `-mno-fpvec` leaves them out; with neither, the compiler's default applies, which in Host SDK 1.0.16 selects them. The compiler defines `__IE64_FPVEC__` when they are selected. Build the archive and every consumer translation unit with the same setting: if you pass `-mfpvec` or `-mno-fpvec` to the archive build in `EXTRA_CFLAGS`, pass it to the consumers too.

When they are selected, `shz_vec4_dot` and `shz_vec4_magnitude_sqr` use FIPR, and so do the routines built on them, such as `shz_vec4_dot2`, `shz_vec4_dot3`, the four-element magnitudes and normalisation, `shz_mat4x4_transform_vec4_transpose`, `shz_mat4x4_transform_point3_transpose` and both 2D point transforms. `shz_mat4x4_transform_vec4`, `shz_mat4x4_transform_point3` and the XMTRX routines that transform vectors or points or multiply matrices use FTRV. `shz_quat_dot`, `shz_dot8f`, `shz_mat4x4_transform_vec3`, the transpose XMTRX transforms and the three-element dot products and magnitudes stay on the software path. Results are bit-identical to a `-mno-fpvec` build, except that a NaN result can have a different bit pattern.

A program that uses them needs an engine that sets `IE_SYSINFO_FEATURE_IE64_FPVEC` in `IE_SYSINFO_FEATURES`. The matrix passed to `shz_mat4x4_transform_vec4` or `shz_mat4x4_transform_point3` must be in RAM, not in memory-mapped I/O, because the instructions fault there. When the JIT cannot run an instruction natively, the engine falls back to the interpreter, with the same results.

## FP extension

With `-mfpext`, the compiler defines `__IE64_FPEXT__`, and `shz_fminf` and `shz_fmaxf` use the IE64 FMIN and FMAX instructions, as do the routines built on them, such as `shz_clampf` and the vector minimum, maximum and clamp routines. `shz_inv_sqrtf_fsrra` uses FRSQRT, and so do the reciprocals, divisions, square roots, magnitudes and normalisation built on it. `shz_sincosf` and its degree and 16-bit forms use FSINCOS. Results are bit-identical to a `-mno-fpext` build, except that a NaN result can have a different bit pattern. A program that uses them needs an engine that sets `IE_SYSINFO_FEATURE_IE64_FPEXT`. As with `-mfpvec`, the compiler's default applies when neither option is given, and the archive and its consumers must use the same setting.

## Floating-point behaviour

The API's guarantees cover computed results, not `errno` or the sticky FPSR exception flags, which the IE64 instructions that SH4ZAM uses can still set. The SDK's C library defines `math_errhandling` as `0`.

On IE64, constant arguments give the same results as run-time ones, because the GCC constant-folding paths are compiled out:

- `shz_log2f(1.0f)` gives the run-time approximation, about `0.0573`.
- `shz_sqrtf(x)` computes `(1.0f / sqrtf(x)) * x`, with the IE64 FSQRT instruction, or FRSQRT with `-mfpext`, and rounds the square root, the reciprocal and the product separately, so it can differ from `sqrtf(x)` in the last bit: `shz_sqrtf(7.0f)` is `0x402953fe` in binary32, where `sqrtf(7.0f)` is `0x402953fd`. Either signed zero gives positive zero, and negative numbers, infinities and NaN give NaN.

The sine and cosine routines use the IE64 FSIN and FCOS instructions instead of Picolibc's `sinf()` and `cosf()`, and with `-mfpext` the `shz_sincosf` forms use FSINCOS. Their results can differ slightly from Picolibc's.

For the host fixture comparison, the FIPR, FTRV and FP extension runner and the timing harness, see [Testing and Contributing](/guides/testing-and-contributing/#run-on-intuition-engine-ie64).

## Related

- [Install with CMake](/guides/install-cmake/)
- [Back-ends](/concepts/backends/)
- [Testing and Contributing](/guides/testing-and-contributing/)
