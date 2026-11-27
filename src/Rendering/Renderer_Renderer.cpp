#include "Renderer/Renderer.h"
#include "Graphics/GraphicsDriver.h"
#include "Eclipse/IGraphicsInternal.h"
#include "TexManager/TextureManager.h"
#include "Renderer/MoviePlayerInternal.h"
#include "Graphics/MaterialManager.h"
#include "Physics/PhysicsManager.h"
#include <windows.h>
#include "Renderer/FrameBufferEffects.h"
#include "Multithreading/SynchSafePointer.h"
#include "Renderer/ShaderParameter.h"
#include <vector>

namespace Graphics {
void* __cdecl GetCurrentDriver();
}


namespace Physics {
class DebugLineBatch {
public:
    static DebugLineBatch* Get();
    void Draw(void* material, void* context);
};
}


namespace Renderer {
void* __cdecl GetViewState();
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

extern unsigned char g_rendererSceneEnabled;

namespace Graphics {
class GraphicsDriver;
}


class RenderObject;

namespace Renderer {
void __cdecl CreateMainRenderTarget(unsigned int size);
}


// From src/Rendering/0x004593F0_Renderer_Renderer_SetClearFlags.cpp
// FUNCTION: 0x004593F0
void Renderer::Renderer::SetClearFlags(unsigned int* flags)
{
    unk48 = *flags;
}

// From src/Rendering/0x00459400_Renderer_Renderer_RecoverDevice.cpp
// FUNCTION: 0x00459400
void Renderer::Renderer::RecoverDevice()
{
    device->ResetDevice();
    TexManager::TextureManager::Get()->ReloadTextures(true);
    ::Renderer::CreateMainRenderTarget(1);
    if (g_graphics != 0) {
        g_graphics->MarkMixGuiMoviesDirty();
    }
}

// From src/Rendering/0x00459440_Renderer_Renderer_PresentSurface.cpp
// FUNCTION: 0x00459440
void Renderer::Renderer::PresentSurface()
{
    if (surface0C != 0) {
        static_cast<Graphics::GraphicsDriver*>(Graphics::GetCurrentDriver())->PresentSurface(surface0C);
    }
}

// From src/Rendering/0x004594D0_Renderer_Renderer_ResetDisplay.cpp
// FUNCTION: 0x004594D0
void Renderer::Renderer::ResetDisplay()
{
    if (vf34() != 0) {
        vf34()->SetHidden(true);
    }
    device->ToggleFullscreen();
    TexManager::TextureManager::Get()->ReloadTextures(true);
    ::Renderer::CreateMainRenderTarget(2);
    if (g_graphics != 0) {
        g_graphics->MarkMixGuiMoviesDirty();
    }
    Graphics::MaterialManager::Get()->ReloadShaders();
    if (vf34() != 0) {
        vf34()->OnDeviceReset();
        vf34()->SetHidden(false);
    }
}

// FUNCTION: 0x00459570
bool Renderer::Renderer::AttachWindow(void* hwnd, int* width, int* height, int flag)
{
    Graphics::GetSubmitDriver()->DestroySwapChain((Graphics::SwapChain*)surface0C);
    g_graphics->WaitForRenderThread();
    surface0C = 0;
    ShowWindow((HWND)hwnd, 1);
    if (flag46 == 0) {
        device->SetDisplayMode(width, height, *reinterpret_cast<bool*>(&flag));
        TexManager::TextureManager::Get()->ReloadTextures(true);
    }
    if (flag46 == 1) {
        surface0C = device->CreateSwapChain((HWND__*)hwnd, *width, *height, 1, 1, 0);
    } else {
        surface0C = device->CreateDefaultSwapChain(0);
    }
    return true;
}

// From src/Rendering/0x00459630_Renderer_Renderer_DrawPhysicsDebug.cpp
// FUNCTION: 0x00459630
void Renderer::Renderer::DrawPhysicsDebug()
{
    Physics::PhysicsManager* mgr = Physics::PhysicsManager::Get();
    if (mgr->IsDebugVisualizationEnabled()) {
        void* context = ::Renderer::GetViewState();
        Physics::DebugLineBatch::Get()->Draw(field28, context);
    }
}

// From src/Rendering/0x004598A0_Renderer_Renderer_Clear.cpp
// FUNCTION: 0x004598A0
void Renderer::Renderer::Clear()
{
    if (unk48 != 0) {
        Graphics::GraphicsDriver* drv = (Graphics::GraphicsDriver*)Graphics::GetCurrentDriver();
        drv->SetClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
        drv = (Graphics::GraphicsDriver*)Graphics::GetCurrentDriver();
        drv->Clear(unk48);
    }
}

// From src/Rendering/0x00459B00_Renderer_Renderer_BeginRender.cpp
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

// FUNCTION: 0x00459B90
void Renderer::Renderer::RenderMovieFrame()
{
    if (moviePlayer78 != 0) {
        moviePlayer78->Update(false);
        BeginRender(0);
        moviePlayer78->Draw();
        EndRender(0);
    }
}

// FUNCTION: 0x0045A4F0
void Renderer::Renderer::QueueScreenshot(const ShaderParameter& param)
{
    vec2C.push_back(param);
}

// From src/Rendering/0x0045A9D0_Renderer_Renderer_IsFullScreen.cpp
// FUNCTION: 0x0045A9D0
bool Renderer::Renderer::IsFullScreen()
{
    const DisplaySettings* s = &static_cast<const DisplaySettings&>(device->GetDisplaySettings());
    return s->windowed == false;
}

// FUNCTION: 0x0045AD90
void* Renderer::Renderer::GetTargetTexture(void* out)
{
    volatile int dummy = 0;
    Multithreading::SynchSafePointer<void>* p = (Multithreading::SynchSafePointer<void>*)out;
    p->Multithreading::SynchSafePointer<void>::SynchSafePointer<void>(&synch14);
    return out;
}

// From src/Rendering/0x0045AE70_Renderer_Renderer_CreateForTexture.cpp
// FUNCTION: 0x0045AE70
Renderer::Renderer* __cdecl Renderer::Renderer::CreateForTexture(Graphics::GraphicsDriver* device, const Multithreading::SynchSafePointer<void>& smartPtr)
{
    ::Renderer::Renderer* r = new ::Renderer::Renderer(device, smartPtr);
    if (!r->IsValid()) {
        delete r;
        return 0;
    }
    return r;
}
