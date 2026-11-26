#pragma once

#include <stddef.h>
#include "AnimBase.h"
#include "Map.h"

class AnimClip;

class AnimBase::TreeClipCache {
public:
    TreeClipCache();                                     // 0x00A61610
    ~TreeClipCache();                                    // 0x00A616B0
    int refCount;                                        // +0x00
    Map<int, AnimClip*> gadByRow;                        // +0x04
    Map<int, ClipEventsEntry*> eventsByRow;              // +0x18
};

typedef char TreeClipCache_gadByRow_at_0x04[offsetof(AnimBase::TreeClipCache, gadByRow) == 0x04 ? 1 : -1];
typedef char TreeClipCache_eventsByRow_at_0x18[offsetof(AnimBase::TreeClipCache, eventsByRow) == 0x18 ? 1 : -1];
typedef char TreeClipCache_size_must_be_0x2C[sizeof(AnimBase::TreeClipCache) == 0x2C ? 1 : -1];
