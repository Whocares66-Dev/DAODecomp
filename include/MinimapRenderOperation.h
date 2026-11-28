#pragma once
#include "IGameRenderOperation.h"

namespace GUI
{
class GUIMap
{
  public:
    void SetBrushScale(float scale);
    void BeginMaskRender(bool clear);
    void StampBrush(float *brush);
    void EndMaskRender();
};
} // namespace GUI

__forceinline void ZeroPosition(float *p)
{
    p[0] = 0.0f;
    p[1] = 0.0f;
    p[2] = 0.0f;
}

class MinimapRenderOperation : public IGameRenderOperation
{
  public:
    virtual void Execute(); // override slot 1, matched, 0x007C9840
    virtual void Restore(); /* override slot 2, not yet matched, named after
                               MinimapRefreshOperation::Restore */
    char pad1[8];
    float unk10[3];
    int unk1C;
    GUI::GUIMap *guiMap;
    char pad2[0x30 - 0x24];
    MinimapRenderOperation()
    {
        ZeroPosition(unk10);
        guiMap = 0;
    }
};
