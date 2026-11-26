#pragma once
#include <map>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

class PlotDestinationMap {
public:
    typedef ECBase::ECString Key;
    typedef ECBase::ECDynArray<ECBase::ECString> Value;
    typedef std::map<Key, Value> Map;

    bool Insert(const Key& tag, const Value& plots);        // 0x006F6090
    explicit PlotDestinationMap(Value v0);                  // 0x006F6210
    ~PlotDestinationMap();                                  // 0x006F62C0
    PlotDestinationMap(const PlotDestinationMap& source);   // 0x006F82B0

    Map map;            // +0x00
    Key defaultKey;     // +0x0C
    Value defaultValue; // +0x28
};
