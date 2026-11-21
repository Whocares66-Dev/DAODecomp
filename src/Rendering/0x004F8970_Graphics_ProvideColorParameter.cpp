#include "Renderer/RenderContext.h"  // verified class header (tools/adopt.py)
namespace Renderer {

}

class ColorParameter {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void SetValues(void* values, int count, int arg);
};

class Graphics {
public:
    static bool ProvideColorParameter(int usageId, void* renderContext, void* parameter, int arg4);
};

struct ColorValue {
    float x, y, z, w;
};

// FUNCTION: 0x004F8970
bool Graphics::ProvideColorParameter(int usageId, void* renderContext, void* parameter, int arg4)
{
    ColorValue v = { 0.0f, 0.0f, 0.0f, 0.0f };
    switch (usageId) {
    case 0x10: {
        char* rc = (char*)renderContext;
        *(int*)&v.x = *(int*)(rc + 0xd0);
        *(int*)&v.y = *(int*)(rc + 0xd4);
        *(int*)&v.z = *(int*)(rc + 0xd8);
        *(int*)&v.w = *(int*)(rc + 0xdc);
        break;
    }
    case 0x13: {
        Renderer::RenderContext* rc = (Renderer::RenderContext*)renderContext;
        int* sp = (int*)rc->GetCurrentShaderParam();
        *(int*)&v.x = sp[0];
        *(int*)&v.y = sp[1];
        *(int*)&v.z = sp[2];
        *(int*)&v.w = sp[3];
        break;
    }
    default:
        return false;
    }
    ColorParameter* p = (ColorParameter*)parameter;
    p->SetValues(&v, 0x10, arg4);
    return true;
}
