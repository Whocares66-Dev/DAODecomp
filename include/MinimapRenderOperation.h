#pragma once
#include "IGameRenderOperation.h"
#include "Math/Vector3f.h"

namespace GUI
{
class GUIMap;
}

// sizeof 0x30
class MinimapRenderOperation : public IGameRenderOperation
{
  public:
    virtual void Execute(); // 0x007C9840
    virtual void Restore();
    Vector3f clipPosition; // +0x10
    GUI::GUIMap *guiMap;   // +0x20

    MinimapRenderOperation() : guiMap(0)
    {
    }
};
