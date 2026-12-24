/* SH4ZAM's splash screen on its own: a plain KOS program that plays it twice and exits.
 *
 * The first time, no PVR is running, so the splash starts its own and shuts it down again. The second time, the
 * program has started the PVR with KOS's defaults, and a thread "loads" for 6 s behind the splash: the logo stays
 * up until it is done. Built with AICAFLOW_DIR (see the Makefile), both play the splash's sound. START or A skips,
 * once the load is done; the pad plays with the cloud. */
#include <sh4zam/shz_splash.h>

#include <kos.h>
#include <stdatomic.h>
#include <stdio.h>

#ifdef SHZ_SPLASH_EXAMPLE_AICAFLOW
#include <aicaflow/host.h>
#include <sh4zam/shz_splash_aicaflow.h>
#include <stdalign.h>

alignas(32) static const unsigned char firmware[] = {
#embed <aicaflow.drv>
};
#endif

static void print_frames(const char *name, const shz_splash_frames_t *f) {
    if (!f->frames)
        return;
    printf("SH4ZAM splash, %s: %lu frames, %lu late (%lu by their work; longest gap %lu us); work %lu us mean, "
           "%lu max; loose %lu frames, work %lu us mean, %lu max; wait %lu us mean; points %lu, TA input %lu bytes, "
           "vertex buffer %lu KiB, render %lu us max\n",
           name, (unsigned long)f->frames, (unsigned long)f->late, (unsigned long)f->late_by_work,
           (unsigned long)f->gap_max_us, (unsigned long)f->work_mean_us, (unsigned long)f->work_max_us,
           (unsigned long)f->loose_frames, (unsigned long)f->loose_work_mean_us, (unsigned long)f->loose_work_max_us,
           (unsigned long)f->wait_mean_us, (unsigned long)f->points_max, (unsigned long)f->ta_bytes_max,
           (unsigned long)(f->vertex_buffer_max / 1024u), (unsigned long)f->render_max_us);
}

static void print_stats(int result, const shz_splash_stats_t *s) {
    if (result != SHZ_SPLASH_OK) {
        printf("SH4ZAM splash: not shown (%d)\n", result);
        return;
    }
    printf("SH4ZAM splash: %lu ms, step %lu, %lu points, setup %lu us, %lu frames held as one quad, sound %d, %s\n",
           (unsigned long)(s->length_us / 1000u), (unsigned long)s->step, (unsigned long)s->points,
           (unsigned long)s->setup_us, (unsigned long)s->held_frames, s->sound, s->skipped ? "skipped" : "played out");
    print_frames("loading", &s->loading);
    print_frames("loaded", &s->loaded);
}

static atomic_bool loaded;

static void *load(void *arg) {
    (void)arg;
    thd_sleep(6000);
    atomic_store(&loaded, true);
    return NULL;
}

static bool is_loaded(void *user) {
    (void)user;
    return atomic_load(&loaded);
}

int main(void) {
    shz_splash_options_t options = SHZ_SPLASH_DEFAULTS;
    shz_splash_stats_t stats;
    options.stats = &stats;
#ifdef SHZ_SPLASH_EXAMPLE_AICAFLOW
    /* Without AICAflow the splash still plays, silently. */
    const int init = afx_init(firmware, sizeof(firmware));
    if (init == AFX_OK)
        options.sound = &shz_splash_aicaflow_sound;
    printf("SH4ZAM splash: AICAflow %d\n", init);
#endif

    /* With the splash's own PVR. */
    print_stats(shz_splash_run(&options), &stats);

    /* With the program's, and a load behind it. */
    pvr_init_defaults();
    options.step = shz_splash_step_for(pvr_default_params.vertex_buf_size);
    options.ready = is_loaded;
    kthread_t *loader = thd_create(false, load, NULL);
    print_stats(shz_splash_run(&options), &stats);
    thd_join(loader, NULL);

#ifdef SHZ_SPLASH_EXAMPLE_AICAFLOW
    if (init == AFX_OK)
        afx_shutdown();
#endif
    printf("SH4ZAM splash: done\n");
    return 0;
}
