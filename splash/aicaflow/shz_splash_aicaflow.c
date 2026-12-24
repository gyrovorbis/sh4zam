/* The splash's sound on AICAflow: see include/sh4zam/shz_splash_aicaflow.h. The bank and the two flows are
 * splash/tools/shz_splash_sound.c's (shz_splash_sound_assets.c). Only AICAflow's public host API. */
#include <sh4zam/shz_splash_aicaflow.h>

#include <aicaflow/bank.h>
#include <aicaflow/host.h>
#include <aicaflow/result.h>

#include "shz_splash_sound_assets.h"

static afx_bank_t bank;
static afx_asset_t motor_flow, lock_flow;
static afx_instance_t motor, lock;

/* A flow or bank still in use is freed once its instance is recycled. */
static void unload(void *user) {
    (void)user;
    if (motor)
        (void)afx_instance_stop(motor);
    if (lock)
        (void)afx_instance_stop(lock);
    if (motor_flow)
        (void)afx_asset_release(motor_flow);
    if (lock_flow)
        (void)afx_asset_release(lock_flow);
    /* A stopped flow retains the bank until its instance is recycled: released, the bank goes with the flow. */
    if (bank.asset)
        (void)afx_asset_release(bank.asset);
    bank = (afx_bank_t){ 0 };
    motor_flow = lock_flow = 0;
    motor = lock = 0;
}

/* AICAflow is already running: the program started it. */
static int load(void *user) {
    bank = (afx_bank_t){ 0 };
    motor_flow = lock_flow = 0;
    motor = lock = 0;
    int result = afx_bank_load_memory(&bank, shz_splash_sound_bank, sizeof(shz_splash_sound_bank));
    if (result == AFX_OK)
        result = afx_bank_flow_upload(&bank, shz_splash_sound_motor, sizeof(shz_splash_sound_motor), &motor_flow);
    if (result == AFX_OK)
        result = afx_bank_flow_upload(&bank, shz_splash_sound_lock, sizeof(shz_splash_sound_lock), &lock_flow);
    if (result != AFX_OK)
        unload(user);
    return result;
}

static int start(void *user) {
    (void)user;
    return afx_instance_activate(motor_flow, &motor);
}

/* Each lock rings anew, in the last one's place. */
static void on_lock(void *user) {
    (void)user;
    afx_instance_t next = 0;
    if (afx_instance_replace(lock, lock_flow, &next) == AFX_OK)
        lock = next;
}

static void gain(void *user, uint8_t value) {
    (void)user;
    if (motor)
        (void)afx_instance_gain(motor, value);
    if (lock)
        (void)afx_instance_gain(lock, value);
}

const shz_splash_sound_t shz_splash_aicaflow_sound = {
    .load = load, .start = start, .lock = on_lock, .gain = gain, .unload = unload, .user = NULL
};
