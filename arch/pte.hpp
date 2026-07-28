#pragma once

#include <arch/config.hpp>

namespace arch {

struct sv39_pte_t {
    u64 vaild: 1{};
    u64 read: 1{};
    u64 write: 1{}
    u64 execute: 1{};
    u64 user: 1{};
    u64 global: 1{};
    u64 accessed: 1{};
    u64 dirty: 1 {};

    u64 val: 3{};

    u64 ppn: 44{};
    
    u64 : 7{};

    u64 pbmt: 2{};
    u64 n:1 {};
};


using pte_t = sv39_pte_t;

};