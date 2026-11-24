#pragma once
#include <map>
#include <string>

namespace Graphics {
// One sampler state of a MaterialState (MaterialState::samplerStates, ECDynArray<MaterialSamplerState>; AddSamplerState
// 0x004FB8B0 pushes them). 0x44 bytes. Its destructor is not trivial: the array's _Tidy 0x004FB030 destroys each element
// through 0x004FAB00, which frees the std::string at +0x28 (its buffer +0x2C, size +0x3C, capacity +0x40) and then the
// tree at +0x14 (erase 0x0050B9A0 from its head +0x18, then the head).
struct MaterialSamplerState {
    int stage, state, value;                  // +0x00
    unsigned char useIndex;                   // +0x0C
    char pad0D[3];
    unsigned short index;                     // +0x10
    char pad12[2];
    std::map<int, int> values;                // +0x14 (its key and value types are not settled)
    int unk20, unk24;                         // +0x20
    std::string name;                         // +0x28
};
}
