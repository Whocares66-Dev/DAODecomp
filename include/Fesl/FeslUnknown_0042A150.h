#pragma once

#include "Fesl/Allocator.h"
#include <stdio.h>
#include <stdlib.h>

extern Fesl::Allocator* DAT_00C1D9E0;

namespace Fesl {

// 0x00421420 walks each bucket by following the link at +8.
struct FeslHandlerNode {
    unsigned key;
    void* value;
    FeslHandlerNode* next;
};

// The dispatcher's table at +4 is passed to 0x0042A150 and 0x0042A1B0.
struct FeslUnknown_0042A150 {
    struct Iterator {
        FeslHandlerNode* entry;
        FeslHandlerNode** slot;

        __forceinline Iterator(FeslHandlerNode* entry, FeslHandlerNode** slot)
            : entry(entry), slot(slot) {}
        __forceinline Iterator(const Iterator& other)
            : entry(other.entry), slot(other.slot) {}
    };

    __forceinline ~FeslUnknown_0042A150() { FUN_0042A150(); }
    void FUN_00421420(FeslHandlerNode** table, unsigned count); // 0x00421420
    void FUN_0042A150(); // 0x0042A150
    Iterator FUN_0042A1B0(const unsigned& key); // 0x0042A1B0

    unsigned unk00;
    FeslHandlerNode** buckets;
    unsigned bucketCount;
    unsigned count;
    volatile float unk10;
    volatile float unk14;
    unsigned unk18;
    char pad1C[4];
};

typedef char FeslUnknown_0042A150Size[sizeof(FeslUnknown_0042A150) == 0x20 ? 1 : -1];

} // namespace Fesl
