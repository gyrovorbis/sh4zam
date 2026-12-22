/* The splash's points: see shz_splash_points.h. */
#include "shz_splash_points.h"
#include "shz_splash_logo.h"

#include <stdbool.h>
#include <stddef.h>

/* Whether any pixel of columns X0..X1 - 1, rows Y0..Y1 - 1 is art. */
static bool any_art(unsigned x0, unsigned x1, unsigned y0, unsigned y1) {
    for (unsigned y = y0; y < y1; ++y) {
        const uint8_t *row = shz_splash_logo_mask + y * (SHZ_SPLASH_LOGO_WIDTH / 8u);
        for (unsigned x = x0; x < x1; ++x)
            if (row[x >> 3] >> (x & 7u) & 1u)
                return true;
    }
    return false;
}

unsigned shz_splash_cut(unsigned step, uint8_t *xy, shz_splash_cut_t *cut) {
    if (step < 2u || step > 4u || SHZ_SPLASH_LOGO_FINE_FROM % step)
        return 0;
    /* The bands: block size, first row, end row. */
    const unsigned fine = SHZ_SPLASH_LOGO_FINE_STEP;
    const unsigned bands = step > fine ? 2u : 1u;
    const unsigned size[2] = { step, fine };
    const unsigned top[2] = { 0, SHZ_SPLASH_LOGO_FINE_FROM };
    const unsigned end[2] = { bands == 2u ? SHZ_SPLASH_LOGO_FINE_FROM : SHZ_SPLASH_LOGO_HEIGHT,
                              SHZ_SPLASH_LOGO_HEIGHT };
    unsigned points = 0;
    cut->groups = bands;
    for (unsigned b = 0; b < bands; ++b) {
        const unsigned s = size[b], across = (SHZ_SPLASH_LOGO_WIDTH + s - 1u) / s;
        unsigned count = 0;
        for (unsigned by = top[b] / s; by < (end[b] + s - 1u) / s; ++by) {
            const unsigned y0 = by * s, y1 = y0 + s < end[b] ? y0 + s : end[b];
            for (unsigned bx = 0; bx < across; ++bx) {
                const unsigned x0 = bx * s, x1 = x0 + s < SHZ_SPLASH_LOGO_WIDTH ? x0 + s : SHZ_SPLASH_LOGO_WIDTH;
                if (!any_art(x0, x1, y0, y1))
                    continue;
                if (xy) {
                    xy[0] = (uint8_t)bx;
                    xy[1] = (uint8_t)by;
                    xy += 2;
                }
                ++count;
            }
        }
        cut->size[b] = (uint8_t)s;
        cut->count[b] = (uint16_t)count;
        points += count;
    }
    return points;
}
