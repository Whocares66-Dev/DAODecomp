#include "PCH/GamePCH.h"
#include "DebugOptions.h"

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
