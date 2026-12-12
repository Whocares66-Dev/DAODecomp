#pragma once

#include "MinimapRenderOperation.h"
#include "ExploredAreaMap.h"

// sizeof 0x40
class MinimapRefreshOperation : public MinimapRenderOperation
{
  public:
    virtual void Execute();       // override slot 1, matched, 0x007C9C60
    virtual void Restore();       // override slot 2, matched, 0x007C9DD0
    float brushScale;             // +0x30
    ExploredAreaMap *exploredMap; // +0x34
    MinimapRefreshOperation() : exploredMap(0)
    {
    }
};
