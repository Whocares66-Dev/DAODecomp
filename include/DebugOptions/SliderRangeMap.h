#pragma once
// sizeof 0x30 (proven-class-sizes). A map of slider ranges by name, with a
// default range and a name.
#include <stddef.h>
#include <map>
#include "ECBase/ECString.h"

namespace DebugOptions
{
struct Range
{
    float a; // minimum
    float b; // maximum
    Range() : a(0), b(0)
    {
    }
};

class SliderRangeMap
{
  public:
    SliderRangeMap(float defaultMin, float defaultMax);            // 0x006F89F0
    SliderRangeMap(const SliderRangeMap &other);                   // 0x005E5B30
    ~SliderRangeMap();                                             // 0x005E5AA0
    bool Insert(const ECBase::ECString &name, const Range &range); // 0x006F8960

    std::map<ECBase::ECString, Range> ranges; // +0x0
    ECBase::ECString name;                    // +0xC
    Range range;                              // +0x28
};
} // namespace DebugOptions
typedef char SliderRangeMap_size[sizeof(DebugOptions::SliderRangeMap) == 0x30 ? 1 : -1];
typedef char SliderRangeMap_range[offsetof(DebugOptions::SliderRangeMap, range) == 0x28 ? 1 : -1];
