#include "DebugOptions.h"

// FUNCTION: 0x005E5AA0
DebugOptions::SliderRangeMap::~SliderRangeMap()
{
}

// FUNCTION: 0x006F8960
bool DebugOptions::SliderRangeMap::Insert(const ECBase::ECString &name, const Range &range)
{
    typedef std::map<ECBase::ECString, Range> Map;
    return ranges.insert(Map::value_type(name, range)).second;
}

// FUNCTION: 0x006F89F0
DebugOptions::SliderRangeMap::SliderRangeMap(Range defaultRange)
{
    range = defaultRange;
}

// VC8 emits the map copy constructor out of line here.
#pragma inline_depth(0)
// FUNCTION: 0x005E5B30
DebugOptions::SliderRangeMap::SliderRangeMap(const SliderRangeMap &other)
    : ranges(other.ranges), name(other.name), range(other.range)
{
}
#pragma inline_depth()
