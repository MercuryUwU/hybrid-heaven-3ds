// Force-included into RecompiledFuncs only.
#ifndef HH_HOST_PROTOS_H
#define HH_HOST_PROTOS_H
#include "recomp.h"
// The originals in RecompiledFuncs yield to the patched versions in
// RecompiledPatches (GCC's RECOMP_FUNC is not weak).
#undef RECOMP_FUNC
#define RECOMP_FUNC __attribute__((weak, noipa, optimize("rounding-math")))
#endif
