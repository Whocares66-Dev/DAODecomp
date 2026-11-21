#include "Renderer/LightStatePool.h"  // verified class header (tools/adopt.py)
namespace Renderer {

}

namespace Graphics {
class SubmitDriver {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C(void* resource);
};
void* __cdecl GetSubmitDriver();
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    virtual ~GraphicsStructuresManager();
    void ReleaseDeviceResources();
private:
    int pad0[0xA4 / 4];
public:
    void* unkA8;
    void* unkAC;
    Renderer::LightStatePool lightStatePool;
};
}

// FUNCTION: 0x00575110
void GraphicsStructures::GraphicsStructuresManager::ReleaseDeviceResources()
{
    Graphics::SubmitDriver* drv = (Graphics::SubmitDriver*)Graphics::GetSubmitDriver();
    if (unkA8 != 0) {
        drv->vf6C(unkA8);
        unkA8 = 0;
    }
    if (unkAC != 0) {
        drv->vf6C(unkAC);
        unkAC = 0;
    }
    lightStatePool.ReleaseAll();
}
