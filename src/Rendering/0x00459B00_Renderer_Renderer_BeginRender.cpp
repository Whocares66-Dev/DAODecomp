#include <windows.h>
#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)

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

extern unsigned char g_rendererSceneEnabled;

namespace Renderer {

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
    void BeginRender(void* camera);
    int pad0;
    void* device;
    void* surface0C;
    RenderObject* r10;
    int pad1[(0x44 - 0x14) / 4];
    unsigned char pad2;
    unsigned char flag45;
    short pad3;
    int pad4[(0x60 - 0x48) / 4];
    FrameBufferEffects frameEffects;
    FrameBufferEffects* savedFrameEffects;
    int pad5[(0x7C - 0x78) / 4];
    unsigned char flag7C;
};

}

// FUNCTION: 0x00459B00
void Renderer::Renderer::BeginRender(void* camera)
{
    void* drv = Graphics::GetCurrentDriver();
    g_rendererSceneEnabled = flag7C;
    void* cam = ResolveCamera(camera);
    if (surface0C != 0) {
        ((void (__thiscall*)(void*, void*))(*(void***)drv)[0x100 / 4])(drv, surface0C);
    } else {
        void** dvt = *(void***)drv;
        ((void (__thiscall*)(void*, void*, int, int, int))dvt[0x10c / 4])(drv, r10, 0, 1, 1);
    }
    if (camera != 0) {
        void** vt = *(void***)this;
        void* vs = GetViewState();
        ((void (__thiscall*)(void*, void*, void*))vt[0])(this, cam, vs);
        savedFrameEffects = g_currentFrameBufferEffects;
        FrameBufferEffects* fe = &frameEffects;
        unsigned count = fe->effects.RawLast() - fe->effects.RawFirst();
        if (fe->effects.RawFirst() != 0 && count > 0) {
            g_currentFrameBufferEffects = fe;
        }
    }
}



