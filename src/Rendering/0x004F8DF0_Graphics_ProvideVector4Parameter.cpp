#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace Renderer {
class RenderContext {
public:
    void* GetCurrentShaderParam();
    void* GetCameraPosition();
};
class FrameBufferEffects {
public:
    static unsigned int s_mainWidth;
    static unsigned int s_mainHeight;
    static float s_viewportScaleX;
    static float s_viewportScaleY;
};
}

namespace Core {
class VectorBase {
public:
    void** VectorAtOrDefault(int index);
};
}

__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
    float w;
    Vec4& operator=(const Vec4& o)
    {
        if (this != &o) {
            const int* s = (const int*)&o;
            int* d = (int*)this;
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
            d[3] = s[3];
        }
        return *this;
    }
};

struct Holder {
    char pad[0x80];
    Core::VectorBase vec;
    char pad2[0xe4 - 0x80 - 1];
    int index;
    __forceinline int GetIndex()
    {
        if (this == 0) {
            return -1;
        }
        return index;
    }
};

class Provider {
public:
    virtual void s0();
    virtual void s1();
    virtual void Provide(Vec4* v);
};

class Sink {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void Set(Vec4* v, int size, int arg);
};

class Graphics {
public:
    static bool __cdecl ProvideVector4Parameter(int usageId, void* renderContext, Sink* parameter, int arg4);
};

// FUNCTION: 0x004F8DF0
bool __cdecl Graphics::ProvideVector4Parameter(int usageId, void* renderContext, Sink* parameter, int arg4)
{
    Vec4 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    Vec4* pfVar2;
    switch (usageId) {
    case 0x28:
        pfVar2 = (Vec4*)((Renderer::RenderContext*)renderContext)->GetCameraPosition();
        v = *pfVar2;
        break;
    case 0x13:
        pfVar2 = (Vec4*)((Renderer::RenderContext*)renderContext)->GetCurrentShaderParam();
        v = *pfVar2;
        break;
    case 0x30:
        v.x = (float)Renderer::FrameBufferEffects::s_mainWidth;
        v.y = (float)Renderer::FrameBufferEffects::s_mainHeight;
        v.z = Renderer::FrameBufferEffects::s_viewportScaleX;
        v.w = Renderer::FrameBufferEffects::s_viewportScaleY;
        break;
    case 0x1e: {
#define HOLD (*(Holder**)(*(int*)((int)renderContext + 0xe4) + 0x154))
        Holder* h = HOLD; int uVar3 = h ? h->index : -1;
        _ReadWriteBarrier();
        bool valid = uVar3 >= 0;
        volatile int savedIndex = uVar3;
        if (valid) {
            Provider** piVar4 = (Provider**)h->vec.VectorAtOrDefault(uVar3);
            if (*piVar4 != 0) {
                (*piVar4)->Provide(&v);
            }
        }
        v.w = (float)(int&)savedIndex;
        break;
    }
    default:
        return false;
    }
    parameter->Set(&v, 0x10, arg4);
    return true;
}
