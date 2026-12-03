// The original translation unit of the object 0x00456040..0x004560D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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
#include "Renderer/RenderContext.h"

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
RenderContext s_renderContext;
} // namespace Renderer

// From src/Rendering/0x00456040_Renderer_FrameBufferEffects_DrawFilterQuad.cpp
namespace Renderer
{
// The render context the filter quads draw with, built at startup (0x00ACE530).
static RenderContext s_renderContext;
} // namespace Renderer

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
                    filter->material->Render(quad, &::Renderer::s_renderContext, reinterpret_cast<void *>(1));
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

// From src/Rendering/0x00458B10_Renderer_FrameBufferEffects_Startup.cpp
// The names reach their callees as const ECString& temporaries (a named local
// adds a /GS buffer cookie).
static __forceinline void RegisterTokenObject(const ECBase::ECString &name, void *object)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->RegisterToken(name, static_cast<SmartData::SmartObject *>(object));
}

extern Renderer::FrameBufferEffects g_loadedFrameBufferEffects;

extern Renderer::FrameBufferEffects g_screenFrameBufferEffects;

extern ECBase::ECDynArray<void *> g_autoClearResources;
