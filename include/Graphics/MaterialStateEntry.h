#pragma once
// Drafted by tools/gen_headers.py for Graphics::MaterialStateEntry: verify and
// fix; every line is from what matched files prove. sizeof 0x44 (structs.csv /
// matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECString.h"
#include <map>
#include <stddef.h>

namespace Graphics
{
struct MaterialStateMap
{
    // +0x10 is zeroed with the map (AddSamplerState 0x004FB8B0 at +0x74)
    MaterialStateMap() : unk10(0)
    {
    }
    std::map<int, int> values; // key and value types not settled
    int unkC, unk10;
};

class MaterialStateEntry
{
  public:
    MaterialStateEntry()
    {
    }
    MaterialStateEntry(const MaterialStateEntry &src);          // 0x004FA650
    MaterialStateEntry &operator=(const MaterialStateEntry &o); // 0x004FA350
    ~MaterialStateEntry();                                      // 0x004FA860

    int samplerStage;             // +0x0
    int samplerState;             // +0x4
    int samplerStateValue;        // +0x8
    unsigned char useSamplerName; // +0xC
    char pad_000D[0x3];           // +0xD nothing proves a field here
    int samplerIndex;             // +0x10
    MaterialStateMap samplerIndicesByShader;
    ECBase::PoolCharString samplerName; // +0x28
};
} // namespace Graphics
typedef char
    Graphics__MaterialStateEntry_off_samplerStage[offsetof(Graphics::MaterialStateEntry, samplerStage) == 0x0 ? 1 : -1];
typedef char
    Graphics__MaterialStateEntry_off_samplerState[offsetof(Graphics::MaterialStateEntry, samplerState) == 0x4 ? 1 : -1];
typedef char Graphics__MaterialStateEntry_off_samplerStateValue
    [offsetof(Graphics::MaterialStateEntry, samplerStateValue) == 0x8 ? 1 : -1];
typedef char
    Graphics__MaterialStateEntry_off_useSamplerName[offsetof(Graphics::MaterialStateEntry, useSamplerName) == 0xC ? 1
                                                                                                                  : -1];
typedef char Graphics__MaterialStateEntry_off_samplerIndex[offsetof(Graphics::MaterialStateEntry, samplerIndex) == 0x10
                                                               ? 1
                                                               : -1];
typedef char Graphics__MaterialStateEntry_off_samplerIndicesByShader
    [offsetof(Graphics::MaterialStateEntry, samplerIndicesByShader) == 0x14 ? 1 : -1];
typedef char
    Graphics__MaterialStateEntry_off_samplerName[offsetof(Graphics::MaterialStateEntry, samplerName) == 0x28 ? 1 : -1];
typedef char Graphics__MaterialStateEntry_size[sizeof(Graphics::MaterialStateEntry) == 0x44 ? 1 : -1];
