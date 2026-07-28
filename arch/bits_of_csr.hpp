#pragma once

namespace arch::csr {

#define DETAIL_DEFINE_CSR_METHODS_FOR(CSR)                          \
    SUGGEST_INLINE static CSR read() {                              \
        return stl::bit_cast<CSR##_t>(DETAIL_CSR_READ(CSR));        \
    }                                                               \
                                                                    \
    SUGGEST_INLINE static void write(CSR##_t val) {                 \
        DETAIL_CSR_READ(CSR, val);                                  \
    }                                                               \
                                                                    \
    SUGGEST_INLINE static void set(CSR##_t val) {                   \
        DETAIL_CSR_SET(CSR, val);                                   \
    }                                                               \
                                                                    \
    SUGGEST_INLINE static void clear(CSR##_t val) {                 \
        DETAIL_CSR_CLEAR(CSR, val);                                 \
    }                                                               \
                                                                    \
    SUGGEST_INLINE static CSR##_t read_then_write(CSR##_t val) {    \
        return stl::bit_cast<CSR##_t>(DETAIL_CSR_READ_WRITE(CSR));  \
    }                                                               \
                                                                    \
    SUGGEST_INLINE static CSR##_t read_then_set(CSR##_t val) {      \
        return stl::bit_cast<CSR##_t>(DETAIL_CSR_READ_SET(sstatus));\
    }                                                               \
                                                                    \
    SUGGEST_INLINE static CSR##_t read_then_clear(CSR##_t val) {    \
        return stl::bit_cast<CSR##_t>(DETAIL_CSR_READ_CLEAR(CSR));  \
    }

struct sstatus_t {
    basic_csr_t : 1 {};         // 0
    basic_csr_t sie: 1 {};      // 1
    basic_csr_t : 3 {};         // [4: 2]
    basic_csr_t spie: 1 {};     // 5
    basic_csr_t ube : 1 {};     // 6
    basic_csr_t : 1 {};         // 7
    basic_csr_t spp: 1 {};      // 8
    basic_csr_t vs: 2 {};       // [10: 9]
    basic_csr_t : 2 {};         // [12: 11]
    basic_csr_t fs: 2 {};       // [14: 13]
    basic_csr_t xs: 2 {};       // [16: 15]
    basic_csr_t : 1 {};         // 17
    basic_csr_t sum: 1 {};      // 18
    basic_csr_t mxr: 1 {};      // 19
    basic_csr_t : 3 {};         // [22: 20]
    basic_csr_t spelp: 1 {};    // 23
    basic_csr_t : 7 {};         // [31: 25]
    basic_csr_t uxl: 2 {};      // [33: 32]
    basic_csr_t : 29 {};        // [62: 24]
    basic_csr_t sd: 1 {};       // 63

    DETAIL_DEFINE_CSR_METHODS_FOR(sstatus)
};
static_assert(sizeof(sstatus_t) == sizeof(csr_t));

struct stvec_t {
    basic_csr_t mode: 2{};
    basic_csr_t base: 62{};

    enum Mode: basic_csr_t {
        DIRECT = 0, VECTOR = 1
    };

    SUGGEST_INLINE static stvec_t from(ptr_t base, Mode mode) {
        return {.mode = mode, .base = base >> 2};
    }

    DETAIL_DEFINE_CSR_METHODS_FOR(stvec)
};
static_assert(sizeof(stvec_t) == sizeof(csr_t));

struct sie_t {
    basic_csr_t : 1 {};
    basic_csr_t ssie: 1 {};
    basic_csr_t : 3 {};
    basic_csr_t stie: 1 {};
    basic_csr_t : 3 {};
    basic_csr_t seie: 1 {};
    basic_csr_t : 54 {};

    DETAIL_DEFINE_CSR_METHODS_FOR(sie)
};
static_assert(sizeof(sie_t) == sizeof(csr_t));

struct sip_t {
    basic_csr_t : 1 {};
    basic_csr_t ssip: 1 {};
    basic_csr_t : 3 {};
    basic_csr_t stip: 1 {};
    basic_csr_t : 3 {};
    basic_csr_t seip: 1 {};
    basic_csr_t : 54 {};

    DETAIL_DEFINE_CSR_METHODS_FOR(sip)
};
static_assert(sizeof(sip_t) == sizeof(csr_t));

struct sscratch_t {
    basic_csr_t val;
    DETAIL_DEFINE_CSR_METHODS_FOR(sscratch)
};
static_assert(sizeof(sscratch_t) == sizeof(csr_t));

struct sepc_t {
    basic_csr_t val;
    DETAIL_DEFINE_CSR_METHODS_FOR(sepc)
};
static_assert(sizeof(sepc_t) == sizeof(csr_t));

struct stval_t {
    basic_csr_t val;
    DETAIL_DEFINE_CSR_METHODS_FOR(stval)
};
static_assert(sizeof(stval_t) == sizeof(csr_t));

struct stimecmp_t {
    basic_csr_t val;
    DETAIL_DEFINE_CSR_METHODS_FOR(stimecmp_t)
};
static_assert(sizeof(stimecmp_t) == sizeof(csr_t));

struct scause_t {
    basic_csr_t exception_code: 63{};
    basic_csr_t interrupt: 1{};

    enum Interrupt: basic_csr_t {
        SOFTWARE_INTERRUPTION = 1, TIMER_INTERRUPTION = 5,
        EXTERNAL_INTERRUPTION = 9, COUNTER_OVERFLOW_INTERRUPTION = 13,
    };

    enum Exception: basic_csr_t {
        INSTRUCTION_ADDRESS_MISALIGNED = 0,
        INSTRUCTION_ACCESS_FAULT = 1,
        ILLEGAL_INSTRUCTION = 2,
        BREAKPOINT = 3,
        LOAD_ADDRESS_MISALIGNED = 4,
        LOAD_ACCESS_FAULT = 5,
        STORE_OR_AMO_ADDRESS_MISALIGNED = 6,
        STORE_OR_AMO_ACCESS_FAULT = 7,
        ENVIRONMENT_CALL_FROM_U_MODE = 8,
        ENVIRONMENT_CALL_FROM_S_MODE = 9,
        INSTRUCTION_PAGE_FAULT = 12,
        LOAD_PAGE_FAULT = 13,
        STORE_OR_AMO_PAGE_FAULT = 15,
        SOFTWARE_CHECK = 18
        HARDWARE_ERROR = 19,
    };

    DETAIL_DEFINE_CSR_METHODS_FOR(scause)
};
static_assert(sizeof(scause_t) == sizeof(csr_t));

struct satp_t {
    basic_csr_t ppn: 44{};
    basic_csr_t asid: 16{};
    basic_csr_t mode: 4{};

    enum Mode : basic_csr_t {
        BARE = 0, SV39 = 8, SV48 = 9, SV57 = 10, SV64 = 11
    };

    DETAIL_DEFINE_CSR_METHODS_FOR(satp)
};
static_assert(sizeof(satp_t) == sizeof(csr_t));

} // namespace arch::csr