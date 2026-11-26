#include "PlotDestinationMap.h"

// From src/Game/0x006F6090_PlotDestinationMap_Insert.cpp
// FUNCTION: 0x006F6090
bool PlotDestinationMap::Insert(const Key& tag, const Value& plots)
{
    return map.insert(Map::value_type(tag, plots)).second;
}

// From src/Game/0x006F6210_PlotDestinationMap_PlotDestinationMap.cpp
// FUNCTION: 0x006F6210
PlotDestinationMap::PlotDestinationMap(Value v0)
    : defaultValue(0)
{
    defaultValue = v0;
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
