#pragma once

#include <stl/attributes.hpp>

namespace arch {

SUGGEST_INLINE static void local_fence_i() {
    asm volatile ("fence.i": : : "memory");
}

#define DETAIL_DEFINE_FENCE(PRED, SUCC)                     \
SUGGEST_INLINE static void local_fence_##PRED_##SUCC() {    \
    asm volatile ("fence " #PRED ", " #SUCC : : : "memory");\
}

DETAIL_DEFINE_FENCE(r, r)
DETAIL_DEFINE_FENCE(w, w)
DETAIL_DEFINE_FENCE(rw, r)
DETAIL_DEFINE_FENCE(w, rw)
DETAIL_DEFINE_FENCE(ow, w)

};