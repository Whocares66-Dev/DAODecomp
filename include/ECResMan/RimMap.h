#pragma once
#include <stddef.h>
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECHashMap.h"

namespace ECResMan
{
class ResourceSource;

struct RimEntry
{
    RimEntry() : loaded(false)
    {
    }
    ResourceSource *source; // +0x00
    int priority;           // +0x04
    int state;              // +0x08
    int size;               // +0x0C
    bool loaded;            // +0x10
};

typedef ECBase::ECHashMap<ECBase::ECString, RimEntry> RimMap;
} // namespace ECResMan
