#pragma once

#include <stl/attributes.hpp>
#include <stl/cast.hpp>

namespace arch::csr {

struct csr {
    csr_basic_t val;
};

#define DETAIL_CSR_READ(CSR) ([] SUGGEST_INLINE {   \
    basic_csr_t ret;                                \
    asm volatile (                                  \
        "csrr %[ret], " #CSR                        \
        :[ret] "=r"(ret)                            \
    );                                              \
    return ret;                                     \
}())

#define DETAIL_CSR_WRITE(CSR, val) [] SUGGEST_INLINE {  \
    asm volatile (                                      \
        "csrw " #CSR ", %[val]"                         \
        :                                               \
        :[val] "r"(val)                                 \
    );                                                  \
}()

#define DETAIL_CSR_SET(CSR, val) [] SUGGEST_INLINE {    \
    asm volatile (                                      \
        "csrs " #CSR ", %[val]"                         \
        :                                               \
        :[val] "r"(val)                                 \
    );                                                  \
}()

#define DETAIL_CSR_CLEAR(CSR, val) [] SUGGEST_INLINE {  \
    asm volatile (                                      \
        "csrc " #CSR ", %[val]"                         \
        :                                               \
        :[val] "r"(val)                                 \
    );                                                  \
}()

#define DETAIL_CSR_READ_WRITE(CSR, val) [] SUGGEST_INLINE { \
    basic_csr_t ret;                                        \
    asm volatile (                                          \
        "csrrw %[ret], " #CSR ", %[val]"                    \
        :[ret] "=r"(ret)                                    \
        :[val] "r"(val)                                     \
    );                                                      \
    return ret;
}()

#define DETAIL_CSR_READ_SET(CSR, val) [] SUGGEST_INLINE {   \
    basic_csr_t ret;                                        \
    asm volatile (                                          \
        "csrrs %[ret], " #CSR ", %[val]"                    \
        :[ret] "=r"(ret)                                    \
        :[val] "r"(val)                                     \
    );                                                      \
    return ret;                                             \
}

#define DETAIL_CSR_READ_CLEAR(CSR, val) [] SUGGEST_INLINE { \
    asm  volatile (                                         \
        "csrrc " #CSR ", %[val]"                            \
        :[ret] "=r"(ret)                                    \
        :[val] "r"(val)                                     \
    );                                                      \
    return ret;                                             \
}


} // namespace arch::csr

namespace csr = arch::csr;
