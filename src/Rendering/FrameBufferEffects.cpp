// The original translation unit of the object 0x00456040..0x004560D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "Graphics/GraphicsDriver.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/VertexStreamList.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/FrameBufferResource.h"
#include <algorithm>
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/RenderContext.h"
#include "TexManager/TextureManager.h"
#include "SmartData/TokenManager.h"
#include "Renderer/ICameraInternal.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/Renderer.h"
#include "Graphics/RenderTarget.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Multithreading/Mutex.h"
#include "FixedArray.h"
#include <string.h>

typedef std::map<ECBase::ECString, Multithreading::SynchSafePointer<int> > SharedTargetMap;

#include "Graphics/MaterialObjectInstance.h"
#include "Gff4/StructReader.h"
#include "Gff4/ImageView.h"
#include "Resources.h"

// The reader's four words as the original's inline setter wrote them.
__forceinline void SetList(Gff4::ListReader &list, char *ptr, void *image, unsigned size, unsigned type)
{
    list.base = ptr;
    list.fieldBase = (int)image;
    list.imageSize = size;
    list.elementType = type;
}

__forceinline ::Renderer::FrameBufferEffect *ReadEffect(::Renderer::FrameBufferEffect *&effect)
{
    _ReadWriteBarrier();
    return effect;
}

namespace Renderer
{
void *__cdecl GetPreallocatedResource(int index);

}

// From
// src/Rendering/0x00455F50_Renderer_FrameBufferEffects_ForgetBoundTarget.cpp

namespace Renderer
{
// The filter quads' render context (0x00C1E930), this file's global: constructed at startup by the initializer
// table (0x00ACE530; its constructor stores the matrices with movaps: 16-aligned)
// FUNCTION: 0x00ACE530 Renderer::`dynamic initializer for 's_renderContext''
// FUNCTION: 0x00AD5410 Renderer::`dynamic atexit destructor for 's_renderContext''
RenderContext s_renderContext;
} // namespace Renderer

Multithreading::Mutex g_renderTargetMutex(1, 0);

namespace Renderer
{
FixedArray<unsigned int> s_boundTargets(0); // 0x00C1E8D0: the target bound in each of the 5 slots

void SetRenderTarget(void *view, unsigned int slot);

// FUNCTION: 0x00456000
void __cdecl BindMainRenderTarget(unsigned char flag)
{
    SetRenderTarget(g_mainRenderTarget, 0u);
    if (flag != 0)
    {
        Graphics::IViewport *viewport = g_mainRenderTarget->viewport;
        D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
        dev->ApplyViewport(viewport);
    }
}
} // namespace Renderer

// From src/Rendering/0x00456040_Renderer_FrameBufferEffects_DrawFilterQuad.cpp
// FUNCTION: 0x00456040
void ::Renderer::FrameBufferEffects::DrawFilterQuad(void *filterP, void *semanticP)
{
    static void *s_overrideQuad;
    static unsigned char s_keepOverrideQuad;

    FrameBufferFilter *filter = static_cast<FrameBufferFilter *>(filterP);
    Graphics::MaterialSemantic *semantic = (Graphics::MaterialSemantic *)semanticP;
    if (filter != 0)
    {
        if (semantic != 0)
        {
            if (semantic->GetTechnique() != 0)
            {
                if (filter->enabled != 0)
                {
                    void *quad = s_overrideQuad;
                    if (quad == 0)
                    {
                        quad = s_fullScreenQuad;
                    }
                    filter->material->SetSemanticOverride(semantic, 1);
                    bool set = false;
                    if (::Renderer::g_effectPassFlag == 0)
                    {
                        ::Renderer::SetEffectPassFlag();
                        set = true;
                    }
                    filter->material->Render(quad, &::Renderer::s_renderContext, 1);
                    if (set)
                    {
                        ::Renderer::ClearEffectPassFlag();
                    }
                    if (s_overrideQuad != 0 && s_keepOverrideQuad == 0)
                    {
                        s_overrideQuad = 0;
                    }
                }
            }
        }
    }
}

namespace Renderer
{
// FUNCTION: 0x004560D0
void *GetColorCurveTextureRef(void)
{
    void *p = &g_defaultColorCurveTexture;
    if (g_areaColorCurveTexture.target != 0)
    {
        p = &g_areaColorCurveTexture;
    }
    return p;
}
} // namespace Renderer

namespace Gff4
{
void *ReadStringPtrAt(void *base, int offset);
}

// FUNCTION: 0x00456140
void *Gff4::ReadStringPtrAt(void *base, int offset)
{
    int v;
    memcpy(&v, static_cast<const char *>(base) + offset, sizeof(v));
    if (v != -1)
    {
        return static_cast<char *>(base) + v + 4;
    }
    return L"";
}

// From src/Rendering/0x00458B10_Renderer_FrameBufferEffects_Startup.cpp
// The names reach their callees as const ECString& temporaries (a named local
// adds a /GS buffer cookie).

extern Renderer::FrameBufferEffects g_loadedFrameBufferEffects;

extern Renderer::FrameBufferEffects g_screenFrameBufferEffects;

extern ECBase::ECDynArray<void *> g_autoClearResources;
