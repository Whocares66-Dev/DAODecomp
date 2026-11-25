#pragma once
// Drafted by tools/gen_headers.py for Physics::VariableSetPool: verify and fix; every line is from what matched files prove.
// sizeof 0x44 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"
#include <vector>
#include <stddef.h>

namespace Physics {
class VariableSetPool {
public:

    std::vector<void*> unk00;  // +0x0
    std::vector<unsigned int> unk10;  // +0x10
    unsigned int unk20;  // +0x20
    Multithreading::Mutex mutex24;  // +0x24
};
}
typedef char Physics__VariableSetPool_off_unk00[offsetof(Physics::VariableSetPool, unk00) == 0x0 ? 1 : -1];
typedef char Physics__VariableSetPool_off_unk10[offsetof(Physics::VariableSetPool, unk10) == 0x10 ? 1 : -1];
typedef char Physics__VariableSetPool_off_unk20[offsetof(Physics::VariableSetPool, unk20) == 0x20 ? 1 : -1];
typedef char Physics__VariableSetPool_off_mutex24[offsetof(Physics::VariableSetPool, mutex24) == 0x24 ? 1 : -1];
typedef char Physics__VariableSetPool_size[sizeof(Physics::VariableSetPool) == 0x44 ? 1 : -1];
