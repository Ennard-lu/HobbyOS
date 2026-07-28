#pragma once

#include <stl/types.hpp>
#include <stl/attributes.hpp>
#include <stl/expected.hpp>

namespace sbi {

struct result_t {
    long error;
    union {
        long value;
        unsigned long uvalue;
    };
};

enum ResultCode : long {
    SUCCESS = 0, FAIL = -1, NOT_SUPPORTED = -2, INVALID_PARAM = -3,
    DENIED = -4, INVALID_ADDRESS = -5, ALREADY_AVAILABLE = -6,
    ALREADY_STARTED = -7, ALREADY_STOPPED = -8, NO_SHMEM = -9,
    INVALID_STATE = -10, BAD_RANGE = -11, TIMEOUT = -12, IO = -13,
    DENIED_LOCKED = -14 
};

namespace detail {

SUGGEST_INLINE static result_t ecall_with_0_args(long fid, long eid) {
    register long a0 asm("a0") = 0;
    register long a1 asm("a1") = 0;
    register long a6 asm("a6") = fid;
    register long a7 asm("a7") = eid;
    
    asm volatile (
        "ecall"
        : 
        : "r"(a6), "r"(a7)
        : "a0", "a1"
    );

    return result_t{a0, a1};
}

SUGGEST_INLINE static result_t ecall_with_1_args(long arg0, long fid, long eid) {
    register long a0 asm("a0") = arg0;
    register long a1 asm("a1") = 0;
    register long a6 asm("a6") = fid;
    register long a7 asm("a7") = eid;
    
    asm volatile (
        "ecall"
        : "+r"(a0)
        : "r"(a6), "r"(a7)
        : "a1"
    );

    return result_t{a0, a1};
}

SUGGEST_INLINE static result_t ecall_with_2_args(long arg0, long arg1, long fid, long eid) {
    register long a0 asm("a0") = arg0;
    register long a1 asm("a1") = arg1;
    register long a6 asm("a6") = fid;
    register long a7 asm("a7") = eid;
    
    asm volatile (
        "ecall"
        : "+r"(a0), "+r"(a1)
        : "r"(a6), "r"(a7)
    );

    return result_t{a0, a1};
}

SUGGEST_INLINE static result_t ecall_with_3_args(long arg0, long arg1, long arg2, long fid, long eid) {
    register long a0 asm("a0") = arg0;
    register long a1 asm("a1") = arg1;
    register long a2 asm("a2") = arg2;
    register long a6 asm("a6") = fid;
    register long a7 asm("a7") = eid;
    
    asm volatile (
        "ecall"
        : "+r"(a0), "+r"(a1), "=r"(a2)
        : "r"(a6), "r"(a7)
    );

    return result_t{a0, a1};
}

};

result_t get_spec_version();
result_t get_impl_id();
result_t get_impl_version();
result_t probe_extension(long extension);

result_t send_ipi(unsigned long hart_mask, unsigned long hart_mask_base);

result_t console_write(unsigned long size, unsigned long base_address_lo, unsigned long base_address_hi);
result_t console_read(unsigned long size, unsigned long base_address_lo, unsigned long base_address_hi);

};