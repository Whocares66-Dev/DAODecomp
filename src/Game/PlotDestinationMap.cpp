#include <vector>
#include "../../include/PlotDestinationMap.h"

// From src/Game/0x006F6090_PlotDestinationMap_Insert.cpp
// FUNCTION: 0x006F6090
bool PlotDestinationMap::Insert(void* tag, void* plots)
{
    int out[3];
    bool r = ((bool*)FUN_006F5EA0(out, &std::pair<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >((ECBase::ECString*)tag, (ECBase::ECDynArray<ECBase::ECString>*)plots)))[8];
    return r;
}

// From src/Game/0x006F6210_PlotDestinationMap_PlotDestinationMap.cpp
// FUNCTION: 0x006F6210
PlotDestinationMap::PlotDestinationMap(std::vector<ECBase::ECString> v0)
    : defaultValue(0)
{
    ((ECBase::ECDynArray<ECBase::ECString>&)defaultValue).operator=(&v0);
}

// From src/Game/0x006F62C0_PlotDestinationMap_PlotDestinationMap.cpp
// FUNCTION: 0x006F62C0
PlotDestinationMap::~PlotDestinationMap()
{
}

// From src/Game/0x006F82B0_PlotDestinationMap_PlotDestinationMap_constPlotDestinationMap.cpp
// FUNCTION: 0x006F82B0
PlotDestinationMap::PlotDestinationMap(const PlotDestinationMap& source)
    : map(source.map), defaultKey(source.defaultKey), defaultValue(source.defaultValue)
{
}

