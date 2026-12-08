#pragma once

#include <stddef.h>
#include "AnimBase.h"
#include "Map.h"

class AnimClip;

class AnimBase::TreeClipCache
{
  public:
    TreeClipCache();                         // 0x00A61610
    ~TreeClipCache();                        // 0x00A616B0
    int refCount;                            // +0x00
    Map<int, AnimClip *> gadByRow;           // +0x04
    Map<int, ClipEventsEntry *> eventsByRow; // +0x18
};
