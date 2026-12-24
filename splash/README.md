# SH4ZAM splash screen

`libsh4zam_splash.a` plays SH4ZAM's splash screen in a KallistiOS program on the Dreamcast:

- **Picture:** the 384x256 "GAINZ / POWERED BY SH4ZAM" logo, as Sonic Adventure's Dreamcast port shows it,
  starts as a chaos of points leaning left in a turning cloud: clumps, streams and loose points, each on an orbit
  of its own. Every point is a sprite textured with its own block of the logo. The points gather, staggered from
  the centre outwards, and land on the logo's exact picture, 300x200 at the screen's centre on a 480-line screen.
  The logo locks into place 2.9 s in, a ripple runs out from its centre, and a 0.3 s crossfade swaps the points
  for one quad of the picture.
- **Sound** (optional, with AICAflow): a motor spins up as the points gather; a clunk and a ring sound as the logo
  locks.
- **Pad:** the stick or D-pad turns the view and speeds up the orbits, the triggers scatter the points, B, X or Y
  bursts them, and START or A skips.

Untouched, it takes 4.8 s. All of its math goes through SH4ZAM: XMTRX for the view and every point, FSCA for the
orbits, FSRRA for the reciprocals and roots.

## Building

The library is for KallistiOS only. The core library, `libsh4zam.a`, and its host builds do not change.

With the Makefile, from this directory:

```sh
source /opt/toolchains/dc/kos/environ.sh
make                                     # build/libsh4zam_splash.a
make aicaflow AICAFLOW_DIR=/abs/path     # also build/libsh4zam_splash_aicaflow.a, the sound
```

The Makefile compiles with `-DNDEBUG`; `make DEBUG=1` keeps SH4ZAM's run-time checks on in the splash's code.

With CMake, from the repository's root:

```sh
kos-cmake -S . -B build -DSHZ_ENABLE_SPLASH=on -DCMAKE_BUILD_TYPE=Release \
    [-DSHZ_SPLASH_AICAFLOW_DIR=/abs/path]
make -C build sh4zam_splash [sh4zam_splash_aicaflow]
```

`SHZ_ENABLE_SPLASH` is off by default. The `sh4zam_splash` target links `sh4zam` and exports
`splash/include`.

Link, in this order: `libsh4zam_splash_aicaflow.a` (with the sound), `libsh4zam_splash.a`, `libsh4zam.a`, and
then AICAflow's `libaicaflow_host.a` (with the sound). Without the sound, the splash has no AICAflow dependency at
all.

[`example/splash`](../example/splash) is a complete program: `make` there, or `make AICAFLOW_DIR=/abs/path` for
the sound.

## Use

```c
#include <sh4zam/shz_splash.h>

shz_splash_options_t options = SHZ_SPLASH_DEFAULTS;
shz_splash_run(&options);
```

`shz_splash_run()` owns the screen until the splash has faded out, then returns. It returns `SHZ_SPLASH_OK`, or a
negative `shz_splash_result_t` when it could not be shown, in which case nothing was drawn and nothing is left
allocated.

| Option | Default | |
| --- | --- | --- |
| `.step` | 4 | A point is a block of step x step pixels: 2, 3 or 4. Smaller is finer and costs more. |
| `.skippable` | true | START or A skips, once `.ready` says so. |
| `.interactive` | true | The pad plays with the cloud. |
| `.ready`, `.user` | NULL | Asked every frame: the logo stays up until it returns true. |
| `.background_from` | black | The screen before, 0xRRGGBB: the splash fades from it to black. |
| `.background_to` | black | The screen after: the splash fades from black to it. |
| `.sound` | NULL | A `shz_splash_sound_t`, or NULL for silence. |
| `.stats` | NULL | Where to write the splash's numbers (`shz_splash_stats_t`). |

### Loading behind the splash

The splash calls `pvr_wait_ready()` once a frame. A program can load on another thread and tell the splash when
it is done:

```c
static atomic_bool loaded;
static bool is_loaded(void *user) { (void)user; return loaded; }

options.ready = is_loaded;
```

While the pad is played, the splash stays up, up to 30 s after `.ready` returns true.

### The PVR

If the program has not started the PVR, `shz_splash_run()` starts its own (the opaque and translucent lists, a
vertex buffer sized for the step) and shuts it down again before it returns.

If the PVR is running, the splash draws into it. It then needs:

- the opaque and translucent lists, at any bin size; other lists are left empty;
- vertex submission through the store queues (`pvr_dr`), not vertex DMA;
- a vertex buffer large enough for the step:

| Step | Points | Vertex buffer used | Fits |
| --- | --- | --- | --- |
| 4 | 4397 | 463 KiB | 512 KiB, KOS's default |
| 3 | 7212 | 760 KiB | 1 MiB |
| 2 | 15240 | about 1.6 MiB | 2 MiB |

`shz_splash_vertex_bytes(step)` gives the size with a margin, and `shz_splash_step_for(bytes)` the finest step
that fits a buffer. Otherwise `SHZ_SPLASH_BAD_PVR` comes back for a missing list or vertex DMA.

The splash sets the PVR's background colour each frame and leaves it at `.background_to`. XMTRX is not
preserved.

It also takes, for its length:

- **VRAM:** 256 KiB for the picture's 512x256 RGB565 texture;
- **Heap:** 50 bytes a point for the orbits (220 KB at step 4), plus 96 KiB while the texture is made.

### Sound

The splash plays no sound of its own. A program gives it one through `.sound`: a `shz_splash_sound_t` of
callbacks, `load` before the first frame, `start` at the first frame, `lock` each time the logo locks into place,
`gain` while it fades out, and `unload` at the end.

With AICAflow, `libsh4zam_splash_aicaflow.a` provides one:

```c
#include <sh4zam/shz_splash_aicaflow.h>

afx_init(firmware, sizeof(firmware));
options.sound = &shz_splash_aicaflow_sound;
```

It is a bank of two samples, 22050 Hz ADPCM, 55 KB of AICA RAM, and a flow of one note for each. The motor starts
at the first frame, so its spin-up peaks at the lock. The clunk starts on the frame where the logo locks, so it
lands on the lock even when the pad holds the points back. It needs two free channels, leaves the DSP alone, and
frees the bank and flows as the splash ends.

### Numbers

With `.stats` set, the splash writes its length, the step and points, and for the frames while `.ready` was false
and after: frames, late frames, the work a frame (mean and maximum, also while the points are loose), the vertex
buffer used and the render time. [`example/splash`](../example/splash) prints them.

## Generated files

- `source/shz_splash_logo.h`: the logo's palette, PRS stream and art mask, by `tools/shz_splash_logo.py`
  (`make logo`). It reads Sonic Adventure's `engine/dc/sh4zam_splash.c`, or the header itself
  (`make logo` without `SA_SPLASH`).
- `aicaflow/shz_splash_sound_assets.c` and `.h`: the sound's bank and flows, by `tools/shz_splash_sound.c`
  (`make sound-assets AICAFLOW_DIR=/abs/path`). It synthesises both samples, the same every build, compiles them
  with AICAforge, and writes `build/host/shz_splash_sound.wav` to listen to.

The logo is SH4ZAM's own, under SH4ZAM's MIT licence.
