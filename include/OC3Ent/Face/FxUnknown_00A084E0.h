#pragma once
#include "OC3Ent/Face/FxMemoryAllocationPolicy.h"

namespace OC3Ent
{
namespace Face
{

// Provisional class names for the allocator pool and its blocks.
// Pool block. FxAlloc and FxFree use the first byte of each vacant
// element as its link to the next vacant element.
struct FxUnknown_00A08540
{
    unsigned char *data;
    unsigned int size;
    unsigned char first;
    unsigned char freeCount;
    FxUnknown_00A08540 *next;

    void Initialize(unsigned int stride, unsigned char count); // 0x00A08540
};

struct FxUnknown_00A084E0
{
    unsigned int stride;
    unsigned char count;
    FxUnknown_00A08540 *head;

    FxUnknown_00A084E0(); // 0x00A084E0
    ~FxUnknown_00A084E0()
    {
    }
    void Clear(); // 0x00A084F0
};

// 0x00A08650 allocates 0x10 bytes per block. 0x00A08590 walks pools at a 0xC
// stride.
typedef char FxPoolBlock_size[sizeof(FxUnknown_00A08540) == 0x10 ? 1 : -1];
typedef char FxPool_size[sizeof(FxUnknown_00A084E0) == 0xC ? 1 : -1];

} // namespace Face
} // namespace OC3Ent
