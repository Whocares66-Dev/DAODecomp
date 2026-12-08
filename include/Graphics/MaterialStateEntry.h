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
    MaterialStateMap() : defaultValue(0)
    {
    }
    std::map<int, int> values; // key and value types not settled
    int defaultKey, defaultValue;
};

class MaterialStateEntry
{
  public:
    MaterialStateEntry()
    {
    }
    // Copy ctor (0x004FA650) and dtor (0x004FA860) are compiler-generated inline.
    MaterialStateEntry &operator=(const MaterialStateEntry &o); // 0x004FA350

    int samplerStage;             // +0x0
    int samplerState;             // +0x4
    int samplerStateValue;        // +0x8
    unsigned char useSamplerName; // +0xC
    int samplerIndex;             // +0x10
    MaterialStateMap samplerIndicesByShader;
    ECBase::PoolCharString samplerName; // +0x28
};
} // namespace Graphics
