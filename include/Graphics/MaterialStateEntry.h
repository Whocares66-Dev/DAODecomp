#pragma once
// Drafted by tools/gen_headers.py for Graphics::MaterialStateEntry: verify and
// fix; every line is from what matched files prove. sizeof 0x44 (structs.csv /
// matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECString.h"
#include <map>
#include <stddef.h>
class MaterialStateEntry;
class MaterialStateMap;

namespace Graphics
{
class MaterialStateEntry
{
  public:
    MaterialStateEntry(const MaterialStateEntry &src);          // 0x004FA650
    MaterialStateEntry &operator=(const MaterialStateEntry &o); // 0x004FA350
    ~MaterialStateEntry();                                      // 0x004FA860

    int unk0;                 // +0x0
    int unk4;                 // +0x4
    int unk8;                 // +0x8
    unsigned char unkC;       // +0xC
    char pad_000D[0x3];       // +0xD nothing proves a field here
    int unk10;                // +0x10
    std::map<int, int> unk14; // +0x14, as in MaterialSamplerState
    int unk20, unk24;
    ECBase::PoolCharString unk28; // +0x28
};
} // namespace Graphics
typedef char Graphics__MaterialStateEntry_off_unk0[offsetof(Graphics::MaterialStateEntry, unk0) == 0x0 ? 1 : -1];
typedef char Graphics__MaterialStateEntry_off_unk4[offsetof(Graphics::MaterialStateEntry, unk4) == 0x4 ? 1 : -1];
typedef char Graphics__MaterialStateEntry_off_unk8[offsetof(Graphics::MaterialStateEntry, unk8) == 0x8 ? 1 : -1];
typedef char Graphics__MaterialStateEntry_off_unkC[offsetof(Graphics::MaterialStateEntry, unkC) == 0xC ? 1 : -1];
typedef char Graphics__MaterialStateEntry_off_unk10[offsetof(Graphics::MaterialStateEntry, unk10) == 0x10 ? 1 : -1];
typedef char Graphics__MaterialStateEntry_off_unk14[offsetof(Graphics::MaterialStateEntry, unk14) == 0x14 ? 1 : -1];
typedef char Graphics__MaterialStateEntry_off_unk28[offsetof(Graphics::MaterialStateEntry, unk28) == 0x28 ? 1 : -1];
typedef char Graphics__MaterialStateEntry_size[sizeof(Graphics::MaterialStateEntry) == 0x44 ? 1 : -1];
