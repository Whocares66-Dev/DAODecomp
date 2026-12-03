// The original translation unit of the object 0x0045E110..0x0045E820 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original translation unit of the object 0x0045E110..0x0045E820 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "VC8StringOperations.h"
#include "Graphics/GraphicsDriver.h"
#include "Renderer/FBVector4fResource.h"
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)

inline void *operator new(unsigned, int *p)
{
    return p;
}

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

int __cdecl swscanf(const wchar_t *buffer, const wchar_t *format, ...);

#include "Renderer/FBIBindTarget.h"
#include "Renderer/FrameBufferEffects.h" // verified class header (tools/adopt.py)
#include "D3DDriver/D3DGraphicsDriverManager.h"

namespace Renderer
{
void SetRenderTarget(void *view, unsigned int slot);

}

// From
// src/Rendering/0x0045E110_Renderer_FBVector4fResource_FBVector4fResource.cpp
// FUNCTION: 0x0045E110
Renderer::FBVector4fResource::FBVector4fResource(const ECBase::ECString &name) : FrameBufferResource(name, 4)
{
    int tmp[4];
    ((Math::VectorUA4f *)vecRaw)->Math::VectorUA4f::VectorUA4f(*new (tmp) Math::VectorUA4f(0.0f, 0.0f, 0.0f, 0.0f));
}

// From src/Rendering/0x0045E190_Renderer_FBIBindTarget_FBIBindTarget.cpp
// FUNCTION: 0x0045E190
::Renderer::FBIBindTarget::FBIBindTarget(RenderTarget *target, int slot, int viewportMode) : FrameBufferInstruction(10)
{
    if (target == 0 || target->isReady != 0)
    {
        field0C = slot;
        target10 = target;
        field14 = viewportMode == 1;
        if (viewportMode == 1 || viewportMode == 2)
        {
            field18 =
                (RenderObj *)static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver())->CreateViewport();
            RenderView *s = target->view54;
            RenderObj *in = s->viewport;
            unsigned w = s->GetW();
            unsigned h = s->GetH();
            float sy = ::Renderer::FrameBufferEffects::s_viewportScaleY;
            unsigned mh = ::Renderer::FrameBufferEffects::s_mainHeight;
            float sx = ::Renderer::FrameBufferEffects::s_viewportScaleX;
            unsigned mrh = g_mainRenderTarget->GetHeight();
            unsigned mw = ::Renderer::FrameBufferEffects::s_mainWidth;
            unsigned mrw = g_mainRenderTarget->GetWidth();
            field18->Run((unsigned)(((float)mw / (float)mrw) * (float)w),
                         (unsigned)(((float)mh / (float)mrh) * (float)h), (unsigned)((float)w * sx),
                         (unsigned)((float)h * sy), in->Slot7(), in->Slot8());
        }
        else
        {
            field18 = 0;
        }
        enabled = true;
    }
}

// From src/Rendering/0x0045E410_Renderer_FBIBindTarget_Execute.cpp
#define Slot1 GetW
#define Slot2 GetH

// FUNCTION: 0x0045E410
void ::Renderer::FBIBindTarget::Execute()
{
    if (enabled == 0)
    {
        return;
    }
    if (target10 != 0)
    {
        RenderView *first = target10->view54;
        SetRenderTarget(first, slotC);
        RenderView *view = target10->view54;
        Graphics::GraphicsDriver *g = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        RenderObj *o = view->viewport;
        if (flag14 != 0)
        {
            unsigned b = view->Slot1();
            unsigned c = view->Slot2();
            float sy = FrameBufferEffects::s_viewportScaleY;
            unsigned mh = FrameBufferEffects::s_mainHeight;
            float sx = FrameBufferEffects::s_viewportScaleX;
            unsigned d = g_mainRenderTarget->GetHeight();
            unsigned mw = FrameBufferEffects::s_mainWidth;
            unsigned e = g_mainRenderTarget->GetWidth();

            field18->Run((unsigned)(((float)mw / (float)e) * (float)b), (unsigned)(((float)mh / (float)d) * (float)c),
                         (unsigned)((float)b * sx), (unsigned)((float)c * sy), o->Slot7(), o->Slot8());
        }
        if (field18 != 0)
        {
            g->ApplyViewport(field18);
        }
        else
        {
            g->ApplyViewport(o);
        }
        return;
    }
    SetRenderTarget(0, slotC);
}

#undef Slot1
#undef Slot2
#define field18 refreshField18

// From src/Rendering/0x0045E650_Renderer_FBIBindTarget_Refresh.cpp
// FUNCTION: 0x0045E650
void ::Renderer::FBIBindTarget::Refresh()
{
    RenderOwner *owner = field10;
    if (owner)
    {
        ViewScaler *s = owner->scaler;
        if (field18)
        {
            float sy = FrameBufferEffects::s_viewportScaleY;
            float sx = FrameBufferEffects::s_viewportScaleX;
            unsigned h = FrameBufferEffects::s_mainHeight;
            unsigned a = g_mainRenderTarget->GetHeight();
            unsigned w = FrameBufferEffects::s_mainWidth;
            unsigned b = g_mainRenderTarget->GetWidth();
            field18->v4((unsigned)((float)s->v4() * ((float)w / (float)b)),
                        (unsigned)((float)s->v8() * ((float)h / (float)a)), (unsigned)((float)s->v4() * sx),
                        (unsigned)((float)s->v8() * sy), field18->v1C(), field18->v20());
        }
    }
}
