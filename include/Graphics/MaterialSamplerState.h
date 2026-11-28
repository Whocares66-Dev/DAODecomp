#pragma once
#include "ECBase/ECString.h"
#include <map>
#include <string>

namespace Graphics
{
// One sampler state of a MaterialState (MaterialState::samplerStates,
// ECDynArray<MaterialSamplerState>; AddSamplerState 0x004FB8B0 pushes them).
// 0x44 bytes. Its destructor is not trivial: the array's _Tidy 0x004FB030
// destroys each element through 0x004FAB00, which frees the pool char string at
// +0x28 (its buffer +0x2C, size +0x3C, capacity +0x40) and then the tree at
// +0x14 (erase 0x0050B9A0 from its head +0x18, then the head).
struct MaterialSamplerState
{
    int stage, state, value; // +0x00
    unsigned char useIndex;  // +0x0C
    char pad0D[3];
    unsigned int index;          // +0x10 (0x004FA5BA writes all four bytes)
    std::map<int, int> values;   // +0x14 (its key and value types are not settled)
    int unk20, unk24;            // +0x20
    ECBase::PoolCharString name; // +0x28 (MaterialStateEntry::samplerName; GraphicsDriver slot 0x114 takes it)
};
} // namespace Graphics
