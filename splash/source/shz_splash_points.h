/* The splash's points: the logo's mask (shz_splash_logo.h) cut into blocks. Internal to libsh4zam_splash.a, and
 * plain C, so it builds on a host too. */
#ifndef SHZ_SPLASH_POINTS_H
#define SHZ_SPLASH_POINTS_H

#include <stdint.h>

/* The groups of a cut, largest blocks first: their block sizes and how many points each has. */
#define SHZ_SPLASH_GROUPS_MAX 2u
typedef struct {
    unsigned groups;
    uint8_t size[SHZ_SPLASH_GROUPS_MAX];
    uint16_t count[SHZ_SPLASH_GROUPS_MAX];
} shz_splash_cut_t;

/* Cuts the logo at STEP (2, 3 or 4): from SHZ_SPLASH_LOGO_FINE_FROM down into SHZ_SPLASH_LOGO_FINE_STEP blocks
 * when STEP is larger. A block with any art in it is a point. Writes each point's block column and row (one byte
 * each, in blocks of its group's size) to XY, group by group, row by row, unless XY is NULL, and the groups to CUT.
 * Returns the points, or 0 for another step. */
unsigned shz_splash_cut(unsigned step, uint8_t *xy, shz_splash_cut_t *cut);

#endif
