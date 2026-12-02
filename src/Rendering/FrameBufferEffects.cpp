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
#include "TexManager/TextureManager.h"
#include "SmartData/TokenManager.h"
#include "Renderer/ICameraInternal.h"
#include "Renderer/FBRenderTargetResource.h"

template <> ECBase::ECDynArray<Renderer::VertexStreamEntry>::ECDynArray(unsigned int);

template <> void std::vector<Renderer::VertexStreamEntry>::push_back(const Renderer::VertexStreamEntry &);

typedef std::map<ECBase::ECString, Multithreading::SynchSafePointer<int> > SharedTargetMap;

template <> Multithreading::SynchSafePointer<int> &SharedTargetMap::operator[](const ECBase::ECString &name);

template <>
void std::_Sort<Renderer::FrameBufferEffect **, int, int>(Renderer::FrameBufferEffect **,
                                                          Renderer::FrameBufferEffect **, int, int);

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

// From src/Rendering/0x00456040_Renderer_FrameBufferEffects_DrawFilterQuad.cpp
// FUNCTION: 0x00456040
void ::Renderer::FrameBufferEffects::DrawFilterQuad(void *filterP, void *semanticP)
{
    static void *s_overrideQuad;
    static unsigned char s_keepOverrideQuad;
    static int s_renderContext;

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
                    filter->material->Render(quad, &s_renderContext, reinterpret_cast<void *>(1));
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
