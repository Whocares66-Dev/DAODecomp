#pragma once

#include "MinimapRenderOperation.h"
#include "ExploredAreaMap.h"

class MinimapRefreshOperation : public MinimapRenderOperation
{
  public:
    virtual void Execute();       // override slot 1, matched, 0x007C9C60
    virtual void Restore();       // override slot 2, matched, 0x007C9DD0
    float brushScale;             // +0x30 own, 4 files
    ExploredAreaMap *exploredMap; // +0x34 own, 4 files
    char pad_0038[0x8];           // +0x38 to the end, unproven
    MinimapRefreshOperation() : exploredMap(0)
    {
    }
};
