---
title: Using Within a Project
description: Include the SH4ZAM headers and link libsh4zam.a from a KallistiOS Makefile or CMake project
---

In order to use SH4ZAM within your KOS-based Dreamcast project, you must do two things: include the header file(s) within your code, and link to the statically linked library, `libsh4zam.a`, within your build system. Unless you link to SH4ZAM, your project will compile correctly, yet fail to link.

## Include

| Header | Gives you |
| --- | --- |
| `<sh4zam/shz_sh4zam.h>` | The whole C API. |
| `<sh4zam/shz_sh4zam.hpp>` | The whole C++ API (which includes the C API). |
| `<sh4zam/shz_<module>.h>` | One C module: `shz_scalar.h`, `shz_trig.h`, `shz_vector.h`, `shz_quat.h`, `shz_matrix.h`, `shz_xmtrx.h`, `shz_complex.h`, `shz_mem.h`, `shz_cdefs.h`, `shz_version.h`. |
| `<sh4zam/shz_<module>.hpp>` | The same module's C++ API. |

```c
#include <sh4zam/shz_sh4zam.h>     // C
```

```cpp
#include <sh4zam/shz_sh4zam.hpp>   // C++
```

Headers with the `.h` extension hold only documented declarations; implementations live in `inline/` and are pulled in automatically. You never include anything from `inline/` yourself. See [Architecture](/concepts/architecture/).

## Link with a Makefile

To link to SH4ZAM using a standard, KallistiOS-style `Makefile`, pass the `-lsh4zam` flag to the compiler along with any other libraries you are using, which typically looks something like this:

```make
$(TARGET): $(OBJS)
	kos-cc -o $(TARGET) $(OBJS) -lsh4zam
```

The Bruce's Balls example links with `-lsh4zam -lkosutils -lm -Wl,--gc-sections`.

## Link with CMake

To link to SH4ZAM using `cmake` as your build system, add the following line to your `CMakeLists.txt`:

```cmake
target_link_libraries(MyProject PUBLIC -lsh4zam)
```

If SH4ZAM is part of your CMake tree (`add_subdirectory()`), link the `sh4zam` target instead so you also inherit its include path and its `SHZ_BACKEND` / `SHZ_TLS_MODEL` definitions:

```cmake
target_link_libraries(MyProject PUBLIC sh4zam)
```

## Build flags

The SH4 back-end assumes the FPU is in single-precision mode (`-m4-single` or `-m4-single-only`); see [Back-ends](/concepts/backends/#targets-are-not-back-ends) for other modes. Release, profiling and benchmarking builds should define `NDEBUG`. Stock KallistiOS's `environ.sh` leaves it commented out, so Makefile builds need `-DNDEBUG` added to `KOS_CFLAGS`; CMake builds get it from the `Release`, `RelWithDebInfo` and `MinSizeRel` build types, but not from `Debug` or an unset `CMAKE_BUILD_TYPE`. In debug builds nearly every SH4 routine asserts on entry that the FPU is in single-precision mode (FPSCR.PR = 0, and FPSCR.SZ = 0 where it uses paired moves), and memory routines assert alignment and sizes, which costs a register read and a branch per call. A failed FPSCR.PR assertion means `double` code right before the call left the FPU in double-precision mode, where FIPR, FTRV, FSRRA, FSCA, FRCHG and FSCHG are undefined. The rest of the flags that matter are in [Optimization Tips](/guides/optimization/).

## Force the software back-end

On Dreamcast, you can build against SH4ZAM's portable C back-end instead of the SH4 one by defining `SHZ_BACKEND` as `SHZ_SW`. The software back-end is always compiled into `libsh4zam.a`, so the library doesn't need to be rebuilt, and the API is identical, so nothing in your code changes. This is useful for:

- **Bug testing.** If a bug goes away with the software back-end, it's likely in an SH4 routine; if it stays, it's likely in your code.
- **Measuring performance.** Building the same program both ways shows how much the accelerated back-end is actually buying you.

### CMake

Add the definition to your own target:

```cmake
target_compile_definitions(MyProject PRIVATE SHZ_BACKEND=SHZ_SW)
```

If SH4ZAM is part of your CMake tree, set its `SHZ_BACKEND` cache variable before adding it instead. The `sh4zam` target then exports `SHZ_BACKEND=SHZ_SW` to everything that links it:

```cmake
set(SHZ_BACKEND SW CACHE STRING "" FORCE)
add_subdirectory(external/sh4zam)
target_link_libraries(MyProject PUBLIC sh4zam)
```

Or leave `CMakeLists.txt` alone and set it when configuring: `kos-cmake -DSHZ_BACKEND=SW -S . -B build`.

### Makefile

Add the definition to your project's `Makefile`. KallistiOS's `Makefile.rules` passes `CPPFLAGS` to both C and C++ files:

```make
CPPFLAGS += -DSHZ_BACKEND=SHZ_SW
```

Remove it to switch back to the SH4 back-end.

## Check the version you linked

`shz_version.h` lets you compare the headers you compiled against with the library you linked:

```c
#include <assert.h>
#include <sh4zam/shz_version.h>

void check_sh4zam(void) {
    assert(shz_version_linked() == SHZ_VERSION);
}
```

## Related

- [Getting Started](/guides/getting-started/)
- [Install with KallistiOS](/guides/install-kallistios/)
- [Install with CMake](/guides/install-cmake/)
- [Version API](/api/version/)
