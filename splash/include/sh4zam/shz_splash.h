/*! \file
 *  \brief   SH4ZAM splash screen
 *  \ingroup splash
 *
 *  SH4ZAM's logo as a cloud of points that gathers into the picture, for KallistiOS programs on the Dreamcast.
 *
 * \author 2026 SH4ZAM Contributors
 *
 * \copyright MIT License
 */

#ifndef SHZ_SPLASH_H
#define SHZ_SPLASH_H

#include <sh4zam/shz_cdefs.h>

#include <stdbool.h>
#include <stdint.h>

/*! \defgroup splash Splash
    \brief    SH4ZAM's splash screen (KallistiOS only, libsh4zam_splash.a).

    The 384x256 "GAINZ / POWERED BY SH4ZAM" logo, as Sonic Adventure's Dreamcast port shows it, starts as a chaos
    of points (clumps, streams and loose points, each on an orbit of its own) leaning left in a turning cloud. Every
    point is a sprite textured with its own block of the logo. The points gather, eased and staggered from the
    logo's centre outwards, and land on the logo's exact picture, 300x200 at the screen's centre (on a 480-line
    screen). The logo locks into place 2.9 s after the first frame, a ripple runs out from its centre, and then a
    0.3 s crossfade swaps the points for a single quad of the picture. Untouched, the splash takes 4.8 s.

    All of its math goes through SH4ZAM: XMTRX for the view and every point, FSCA for the orbits, FSRRA for the
    reciprocals and roots, and shz_memset().

    The pad, on any controller (with \c .interactive):
    - analog stick or D-pad left and right: turns the view and speeds up every orbit, or reverses it;
    - up and down: tilts the view, which springs back when released;
    - L or R trigger: scatters the points as far as the trigger is pressed;
    - B, X or Y: a burst;
    - START or A (with \c .skippable): skips, once \c .ready says so.

    While the pad is played, the splash stays up, up to 30 s after \c .ready.

    Simplest use:

    \code{.c}
    shz_splash_options_t options = SHZ_SPLASH_DEFAULTS;
    shz_splash_run(&options);
    \endcode

    Requirements:
    - KallistiOS on the Dreamcast. The library links against libsh4zam.a.
    - The PVR: if the program has not started it, shz_splash_run() starts its own (the opaque and translucent lists,
      a vertex buffer sized for the step) and shuts it down before it returns. If the PVR is running, the splash
      draws into it. It then needs:
      - the opaque and translucent lists enabled, at any bin size;
      - vertex submission by the store queues (pvr_dr), not vertex DMA;
      - a vertex buffer large enough for the step (see shz_splash_vertex_bytes() and shz_splash_step_for()).
        KallistiOS's default, 512 KiB, fits step 4.
      It sets the background colour each frame and leaves it at \c .background_to.
    - VRAM: 256 KiB for the picture's 512x256 RGB565 texture, freed before it returns.
    - Heap: 50 bytes a point for the orbits, freed before it returns (220 KB at step 4), and 96 KiB while the
      texture is made.
    - One pvr_wait_ready() a frame. A program that loads behind the splash can do its work there or on another
      thread, and tells the splash when it is done through \c .ready.

    It reads the controllers itself, through KallistiOS's maple API, and plays no sound of its own: a program gives
    it one through \c .sound. With AICAflow, libsh4zam_splash_aicaflow.a provides one (shz_splash_aicaflow_sound
    in <sh4zam/shz_splash_aicaflow.h>): a motor that spins up as the points gather, and a clunk and a ring as the
    logo locks.

    @{
*/

SHZ_DECLS_BEGIN

/*! The splash's sound, played by the program's sound driver.

    Every call is made on the splash's thread, and any may be NULL.
*/
typedef struct shz_splash_sound {
    /*! Before the first frame: loads what the sound needs. Non-zero means there is no sound, and nothing else is
        called. */
    int (*load)(void *user);
    /*! At the splash's first frame: starts the sound. Non-zero means no lock() or gain() calls follow. */
    int (*start)(void *user);
    /*! Each time the logo locks into place: the first time 2.9 s after the first frame, unless the pad holds the
        points back. */
    void (*lock)(void *user);
    /*! The sound's loudness while the splash fades out, from 255 (full) to 0 (silent). */
    void (*gain)(void *user, uint8_t gain);
    /*! After the last frame: stops the sound and frees what load() took. */
    void (*unload)(void *user);
    void *user; //!< Passed to every call.
} shz_splash_sound_t;

/*! Frame numbers, for one phase of the splash. Times are in microseconds. */
typedef struct shz_splash_frames {
    uint32_t frames;             //!< Frames drawn.
    uint32_t late;               //!< Frames whose scene came more than 1.5 frames after the one before.
    uint32_t late_by_work;       //!< Of those, the ones whose work took more than a frame.
    uint32_t gap_max_us;         //!< The longest time from one frame's start to the next's.
    uint32_t work_mean_us;       //!< The work a frame, from the end of its pvr_wait_ready() to pvr_scene_finish().
    uint32_t work_max_us;        //!< The longest work.
    uint32_t wait_mean_us;       //!< Time a frame in pvr_wait_ready().
    uint32_t loose_frames;       //!< Frames before the logo was whole.
    uint32_t loose_work_mean_us; //!< The work of those frames.
    uint32_t loose_work_max_us;  //!< The longest of them.
    uint32_t points_max;         //!< The most points drawn in a frame.
    uint32_t ta_bytes_max;       //!< The most bytes sent to the TA in a frame.
    uint32_t vertex_buffer_max;  //!< The most of the PVR's vertex buffer used, in bytes (pvr_get_stats()).
    uint32_t render_max_us;      //!< The longest render (pvr_get_stats()).
} shz_splash_frames_t;

/*! What the splash did, written when shz_splash_run() returns. */
typedef struct shz_splash_stats {
    uint32_t length_us;          //!< From the first frame to the end of the fade out.
    uint32_t setup_us;           //!< Making the orbits and the texture, before the first frame.
    uint32_t step;               //!< The step used.
    uint32_t points;             //!< The points at that step.
    uint32_t held_frames;        //!< Frames that drew the logo as one quad.
    int sound;                   //!< The sound's load() result (0 also without a sound).
    bool skipped;                //!< Whether START or A skipped it.
    shz_splash_frames_t loading; //!< Frames while \c .ready returned false.
    shz_splash_frames_t loaded;  //!< Frames after that.
} shz_splash_stats_t;

/*! The splash's options. Start them from SHZ_SPLASH_DEFAULTS. */
typedef struct shz_splash_options {
    /*! A point stands for a block of step x step pixels of the 384x256 logo (2x2 in the small
        "POWERED BY SH4ZAM" line): 2, 3 or 4, or 0 for SHZ_SPLASH_STEP_DEFAULT. A smaller step means more points,
        a finer cloud, and more of the vertex buffer and of each frame (see shz_splash_vertex_bytes()). */
    unsigned step;
    /*! START or A on any controller skips the splash, once \c .ready says so (pressed before, it fades out as soon
        as \c .ready returns true). */
    bool skippable;
    /*! The pad plays with the cloud. */
    bool interactive;
    /*! NULL, or asked every frame: the logo stays up until it returns true. */
    bool (*ready)(void *user);
    void *user; //!< Passed to \c .ready.
    /*! The screen's colour before the splash, 0xRRGGBB: it fades from it to black, the logo's background. */
    uint32_t background_from;
    /*! The screen's colour after the splash, 0xRRGGBB: it fades from black to it. */
    uint32_t background_to;
    /*! NULL for a silent splash. Borrowed until shz_splash_run() returns. */
    const shz_splash_sound_t *sound;
    /*! NULL, or where shz_splash_run() writes its numbers. */
    shz_splash_stats_t *stats;
} shz_splash_options_t;

/*! The default step: 4397 points, which fit the default 512 KiB vertex buffer. */
#define SHZ_SPLASH_STEP_DEFAULT 4u

/*! The default options: step 4, skippable, interactive, on black, silent. */
#define SHZ_SPLASH_DEFAULTS                                                                    \
    { .step = SHZ_SPLASH_STEP_DEFAULT, .skippable = true, .interactive = true, .ready = NULL, \
      .user = NULL, .background_from = 0x000000u, .background_to = 0x000000u, .sound = NULL,  \
      .stats = NULL }

/*! shz_splash_run()'s results. */
typedef enum shz_splash_result {
    SHZ_SPLASH_OK        =  0, //!< The splash was shown.
    SHZ_SPLASH_BAD_STEP  = -1, //!< The step is not 2, 3 or 4.
    SHZ_SPLASH_BAD_PVR   = -2, //!< The running PVR lacks the opaque or translucent list, or uses vertex DMA.
    SHZ_SPLASH_NO_VRAM   = -3, //!< No VRAM for the texture.
    SHZ_SPLASH_NO_MEMORY = -4  //!< No heap for the orbits or for unpacking the texture.
} shz_splash_result_t;

/*! Plays the splash, one PVR scene a frame, and returns when it has faded out.

    \p options may be NULL for SHZ_SPLASH_DEFAULTS. Returns SHZ_SPLASH_OK, or a negative shz_splash_result_t if the
    splash could not be shown: then nothing was drawn and nothing is left allocated.
*/
int shz_splash_run(const shz_splash_options_t *options);

/*! The splash's points at \p step (2, 3 or 4), or 0 for another step. */
unsigned shz_splash_points(unsigned step);

/*! The PVR vertex buffer the splash needs at \p step, in bytes: about 108 bytes a point, measured on the console,
    with some margin. 0 for a step other than 2, 3 or 4. */
uint32_t shz_splash_vertex_bytes(unsigned step);

/*! The smallest step, 2 to 4, whose points fit a vertex buffer of \p vertex_buffer_bytes, or 0 if none does. */
unsigned shz_splash_step_for(uint32_t vertex_buffer_bytes);

/*! @} */

SHZ_DECLS_END

#endif
