//! \cond INTERNAL
/*! \file
    \brief SH4 implementation of Quaternion API
    \ingroup quat

    This file contains the Dreamcast implementation routines for
    quaternion math, which have been hand-optimized specifically
    for the SH4 architecture.

    \author 2026 Falco Girgis

    \copyright MIT License

    \important Do not copy this file or its routines into other projects. Use the
               KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
*/
#ifndef SHZ_QUAT_SH4_INL_H
#define SHZ_QUAT_SH4_INL_H

#include "shz_cdefs_sh4.inl.h"

SHZ_FORCE_INLINE shz_quat_t shz_quat_mult_sh4(shz_quat_t q1, shz_quat_t q2) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    shz_quat_t r;

    register float q1x asm("fr4") = (q1.x);
    register float q1y asm("fr5") = (q1.y);
    register float q1z asm("fr6") = (q1.z);
    register float q1w asm("fr7") = (q1.w);


    register float q2x asm("fr8")  = (q2.x);
    register float q2y asm("fr9")  = (q2.y);
    register float q2z asm("fr10") = (q2.z);
    register float q2w asm("fr11") = (q2.w);

    register float t1x asm("fr0");
    register float t1y asm("fr1");
    register float t1z asm("fr2");
    register float t1w asm("fr3");

    t1x = q2w;
    t1y = q2z;
    t1z = -q2y;
    t1w = q2x;

    asm("fipr	fv4, fv0"
        : "+f" (t1w)
        : "f" (q1x), "f" (q1y), "f" (q1z), "f" (q1w),
          "f" (t1x), "f" (t1y), "f" (t1z)
    );

    t1x = -q2z;
    t1y = q2w;
    t1z = q2x;
    SHZ_MEMORY_BARRIER_SOFT();
    r.x = t1w;   // get previous result
    t1w = q2y;

    asm("fipr	fv4, fv0"
        : "+f" (t1w)
        : "f" (q1x), "f" (q1y), "f" (q1z), "f" (q1w),
          "f" (t1x), "f" (t1y), "f" (t1z)
    );

    t1x = q2y;
    t1y = -q2x;
    t1z = q2w;
    SHZ_MEMORY_BARRIER_SOFT();
    r.y = t1w;   // get previous result
    t1w = q2z;

    asm("fipr	fv4, fv0"
        : "+f" (t1w)
        : "f" (q1x), "f" (q1y), "f" (q1z), "f" (q1w),
          "f" (t1x), "f" (t1y), "f" (t1z)
    );
    SHZ_MEMORY_BARRIER_SOFT();

    q2x = -q2x;
    q2y = -q2y;
    q2z = -q2z;

    asm("fipr	fv4, fv8"
        : "+f" (q2w)
        : "f" (q1x), "f" (q1y), "f" (q1z), "f" (q1w),
          "f" (q2x), "f" (q2y), "f" (q2z)
    );

    SHZ_MEMORY_BARRIER_SOFT();
    r.z = t1w;
    SHZ_MEMORY_BARRIER_SOFT();
    r.w = q2w;

    return r;
}

SHZ_FORCE_INLINE shz_vec3_t shz_quat_transform_vec3_sh4(shz_quat_t q, shz_vec3_t v) SHZ_NOEXCEPT {
    SHZ_ASSERT_FPSCR_PR_(0);
    register float qx asm("fr12") = q.x;
    register float qy asm("fr13") = q.y;
    register float qz asm("fr14") = q.z;
    register float qw asm("fr15") = 0.0f;

    register float vx asm("fr8")  = v.x;
    register float vy asm("fr9")  = v.y;
    register float vz asm("fr10") = v.z;
    register float vw asm("fr11") = 0.0f;

    register float tx asm("fr4")  = 2.0f;
    register float ty asm("fr5");
    register float tz asm("fr6")  = q.w;

    asm volatile("fipr   fv12, fv12"
        : "+f" (qw)
        : "f" (qx), "f" (qy), "f" (qz));

    ty = tz * tz;

    asm("fipr   fv12, fv8"
        : "+f" (vw)
        : "f" (qx), "f" (qy), "f" (qz), "f" (qw),
          "f" (vx), "f" (vy), "f" (vz));

    tz *= tx;
    ty -= qw;
    tx *= vw;

    return shz_vec3_dot3(
                shz_vec3_init(tx, ty, tz),
                shz_vec3_init(qx, vx, qy * vz - qz * vy),
                shz_vec3_init(qy, vy, qz * vx - qx * vz),
                shz_vec3_init(qz, vz, qx * vy - qy * vx)
           );
}
//! \endcond

#endif
