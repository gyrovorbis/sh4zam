/*! \file
 *  \brief   SH4ZAM splash screen's sound, played by AICAflow
 *  \ingroup splash
 *
 *  A motor spins up as the points gather; a clunk and a ring sound as the logo locks into place.
 *
 * \author 2026 SH4ZAM Contributors
 *
 * \copyright MIT License
 */

#ifndef SHZ_SPLASH_AICAFLOW_H
#define SHZ_SPLASH_AICAFLOW_H

#include <sh4zam/shz_splash.h>

/*! \addtogroup splash
    @{
*/

SHZ_DECLS_BEGIN

/*! The splash's sound, for shz_splash_options_t's \c .sound.

    In libsh4zam_splash_aicaflow.a, built only against an AICAflow checkout (make -C splash aicaflow
    AICAFLOW_DIR=...). Link it before libsh4zam_splash.a and AICAflow's libaicaflow_host.a. AICAflow must be
    initialised (afx_init()):

    \code{.c}
    shz_splash_options_t options = SHZ_SPLASH_DEFAULTS;
    options.sound = &shz_splash_aicaflow_sound;
    shz_splash_run(&options);
    \endcode

    It loads a bank of two samples (22050 Hz ADPCM, 55 KB of AICA RAM) and a flow for each: the motor, started at
    the splash's first frame, and the lock, started each time the logo locks, the first time 2.9 s in. It needs two
    free AICA channels and leaves the DSP alone. The bank and the flows are freed as the splash ends, or after a
    stop as AICAflow recycles the instances. Load the program's own AICAflow assets from another thread only after
    the splash is over.
*/
extern const shz_splash_sound_t shz_splash_aicaflow_sound;

SHZ_DECLS_END

/*! @} */

#endif
