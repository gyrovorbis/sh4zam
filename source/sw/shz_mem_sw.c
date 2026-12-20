/*! \file
 *  \brief   Out-of-line SW implementation of memory routines.
 *  \ingroup memory
 *
 *  Compiles the shared out-of-line memory routines in shz_mem.inc.c
 *  for the SW back-end. It is only built for platforms without their
 *  own back-end.
 *
 *  \author     2026 Falco Girgis
 *  \copyright  MIT License
 *
 *  \important  Do not copy this file or its routines into other projects. Use the
 *              KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
 */

// Force this translation unit to use the SW back-end.
#undef  SHZ_BACKEND
#define SHZ_BACKEND     SHZ_SW

#define SHZ_IMPL_ATTRS

#include "../shz_mem.inc.c"
