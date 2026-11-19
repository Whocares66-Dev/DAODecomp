#include <windows.h>

namespace Graphics {
class GraphicsDriver {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2(void* a, int b, int c);
    virtual void* s3(void* a, int b, int c, int d, int e, int f);
    virtual void* s4(int a);
};
}

class RenderObject {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
};

extern void* g_currentFrameBufferEffects;
extern int g_lastAppliedMaterialPass;

namespace Renderer {

void* __cdecl ResolveCamera(void* node);
void* __cdecl GetViewState();

class Renderer {
public:
    virtual void ApplyCamera(void* camera, void* viewState);
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual bool AttachWindow(void* hwnd, int* width, int* height, int flag);
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16(int a);
    void DrawPhysicsDebug();
    void EndRender(void* camera);
    int pad0;
    Graphics::GraphicsDriver* device;
    void* swapChain;
    RenderObject* r10;
    int pad1[12];
    unsigned char pad2;
    unsigned char flag45;
    short pad3;
    int pad4[11];
    void* savedFrameEffects;
};

}

// FUNCTION: 0x004598F0
void Renderer::Renderer::EndRender(void* camera)
{
    if (camera != 0 && (g_currentFrameBufferEffects = savedFrameEffects, flag45 != 0)) {
        void* cam = ResolveCamera(camera);
        void** vt = *(void***)this;
        void* vs = GetViewState();
        ((void (__thiscall*)(void*, void*, void*))vt[0])(this, cam, vs);
        DrawPhysicsDebug();
    }
    if (r10 != 0) {
        r10->vfn4();
        if (r10 != 0) {
            r10->vfn6();
        }
    }
    g_lastAppliedMaterialPass = 0;
}
