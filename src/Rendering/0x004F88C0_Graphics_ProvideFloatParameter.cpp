#include "Renderer/RenderContext.h"  // verified class header (tools/adopt.py)
#include "Renderer/FBFloat32Resource.h"  // verified class header (tools/adopt.py)
namespace Renderer {


}

class ShaderParameter {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20(void* data, int size, int arg4);
};

class Graphics {
public:
    char pad0[0x3c];
    float unk3C;
    double unk40;
    static bool __cdecl ProvideFloatParameter(int usageId, void* renderContext, void* parameter, int arg4);
};

extern Graphics* g_graphics;
extern float g_sceneFocalPlane;

// FUNCTION: 0x004F88C0
bool __cdecl Graphics::ProvideFloatParameter(int usageId, void* renderContext, void* parameter, int arg4)
{
    float value;
    switch (usageId) {
    case 0x29:
        value = (float)g_graphics->unk40;
        break;
    case 0x2a:
        value = g_sceneFocalPlane;
        break;
    case 0x2b:
        value = g_graphics->unk3C;
        break;
    case 0xf:
        value = *(float*)((char*)renderContext + 0xe0);
        break;
    case 0x13: {
        Renderer::RenderContext* rc = (Renderer::RenderContext*)renderContext;
        Renderer::FBFloat32Resource* res = (Renderer::FBFloat32Resource*)rc->GetCurrentShaderParam();
        value = res->GetValue();
        break;
    }
    default:
        return false;
    }
    ((ShaderParameter*)parameter)->vf20(&value, 4, arg4);
    return true;
}
