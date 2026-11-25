namespace Renderer {
class ScaleformRenderer {
public:
    bool LoadShaders();
};
void SelectDepthPath();
}


class SceneDataSink {
public:
    virtual void s0();
    virtual void s1();
    virtual void Slot2(void* a, void* b, bool c);
};

class RenderableItem {
public:
    virtual void s0();
    virtual void s1();
    virtual void Draw();
};

#include "Eclipse/IGraphicsInternal.h"
// The exe calls GetRange out of line for this element type (0x005D2480).
template<> void ECBase::ECDynArray<IGameRenderOperation*>::GetRange(IGameRenderOperation** *first, IGameRenderOperation** *last);
// FUNCTION: 0x0052A150
void Eclipse::IGraphicsInternal::ResetDevice()
{
    WaitForRenderThread();
    int a = vf40();
    int b = GetFrequency();
    ((SceneDataSink*)renderThreadDriver)->Slot2(&a, &b, f_c4 == 0);
    if (fieldF0 != 0)
        fieldF0->LoadShaders();
    if (gameRenderingFlag) {
        BuildMixGuiQuad();
        BuildVignetteMesh();
    }
    IGameRenderOperation** begin;
    IGameRenderOperation** end;
    vecRange.GetRange(&begin, &end);
    IGameRenderOperation** it = begin;
    IGameRenderOperation** last = end;
    for (; it < last; ++it) {
        ((RenderableItem*)*it)->Draw();
    }
    f_cb = true;
    f_115 = true;
    Renderer::SelectDepthPath();
}
