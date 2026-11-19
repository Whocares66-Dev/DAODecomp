#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class RenderTarget {
public:
    virtual void vf00();
    virtual int vf04();
    virtual int vf08();
};

extern RenderTarget* g_mainRenderTarget;

void* operator_new(unsigned int size);

namespace Renderer {

class FBRenderTargetResource {
public:
    virtual void vf00();
    virtual bool Create();
    virtual void vf08();
    virtual void vf0C(int flags);
    virtual void vf10();
    virtual void SetFormat(int format);
    int pad4[10];
    int field2C;
    int field30;
    int pad34[0x11];

    FBRenderTargetResource(const std::wstring& name);
    void SetTextureParam8(float value);
    void SetTextureParamC(float value);
};

class FrameBufferEffects {
public:
    int unk0;
    void* first;
    void* last;
    unsigned char enabled;

    static FBRenderTargetResource** s_preallocatedResources;

    void SendEvent(void* arg);
    static void TriggerEvent(int event);
    static void CreatePreallocatedResource();
};

}

// FUNCTION: 0x00458850
void Renderer::FrameBufferEffects::CreatePreallocatedResource()
{
    s_preallocatedResources = (FBRenderTargetResource**)operator_new(4);
    int a = g_mainRenderTarget->vf04();
    int b = g_mainRenderTarget->vf08();
    FBRenderTargetResource* r = new FBRenderTargetResource(L"PreallocatedResource");
    r->field2C = a;
    r->field30 = b;
    r->SetFormat(3);
    if (r->Create()) {
        *s_preallocatedResources = r;
        r->SetTextureParam8(1.0f);
        r->SetTextureParamC(1.0f);
        return;
    }
    r->vf0C(1);
    *s_preallocatedResources = 0;
}
