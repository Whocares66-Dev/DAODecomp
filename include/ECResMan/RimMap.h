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

// The resource manager's rim lookup is the string map with a RimEntry default
// value.
class RimMap : public ECBase::ECHashMap<ECBase::ECString, RimEntry>
{
  public:
    RimMap(RimEntry fallback); // 0x004C77F0
};
} // namespace ECResMan
