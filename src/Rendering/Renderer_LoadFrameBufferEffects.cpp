// The original translation unit of the object 0x004558F0..0x00455910 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FBIDumpRenderTarget.h"
#include "Renderer/FBEffectBuilderXML2.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBIRunSemantic.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/SubmissionQueueProgram.h"
#include <wchar.h>
#include "Multithreading/Mutex.h"
#include "FixedArray.h"
#include <windows.h>
#include "Multithreading/ScopedLock.h"
#include "Graphics/RenderTarget.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Renderer/FBEffectRequest.h"
#include <vector>
#include "ECBase/ECString.h"
#include "CClientOptions.h"
#include "Graphics/MaterialStateManager.h"
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Renderer/Renderer.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Renderer/VertexStreamList.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/FrameBufferResource.h"
#include <algorithm>
#include "TexManager/TextureManager.h"
#include "SmartData/TokenManager.h"
#include "Renderer/ICameraInternal.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Gff4/StructReader.h"
#include "Gff4/ImageView.h"
#include "Resources.h"
#include "SmartData/Attribute.h"
#include "SmartData/MemberIterator.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/TokenPath.h"
#include "SmartData/IAttribute.h"
#include "ECBase/ECDynArray.h"
#include "Gff4/Field.h"
#include "Gff4/ListReader.h"
#include "Gff4/ValueRef.h"
#include <string>
#include <intrin.h>
#include <xmmintrin.h>
#include "Renderer/SubmissionQueueNULL.h"
#include "Renderer/IUmbraRenderer.h"
#include "Renderer/EclipseUmbraServices.h"
#include "Renderer/EclipseToolsetUmbraServices.h"
#include "Umbra/Library.h"
#include "Graphics/Texture.h"
#include "General/SafePointer.h"
#include "VC8StringOperations.h"
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FBBackbufferResource.h"
#include "Renderer/FBEclipseResource.h"
#include "Renderer/FBTextureResource.h"
#include "Console/Console.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/Font.h"
#include "Renderer/MoviePlayerInternal.h"
#include "EclipseGame.h"
#include "Renderer/RenderContext.h"
#include "SpeedTree.h"
#include "Renderer/ShaderParameter.h"
#include "Graphics/MaterialManager.h"
#include "Physics/DebugLineBatch.h"
#include "Physics/PhysicsManager.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Math/VectorUA4f.h"

extern int g_graphicsDetailLevel;

extern void *g_pendingFBBind;

typedef WStringMap<Renderer::FrameBufferResource *>::Map ResourceMap;

typedef ResourceMap::_Mybase ResourceTree;

template <> inline __declspec(noinline) ECBase::ECDynArray<Renderer::FrameBufferStage *>::~ECDynArray()
{
}

template <> inline __declspec(noinline) ECBase::ECDynArray<Renderer::FrameBufferEffect *>::~ECDynArray()
{
}

template <> Renderer::FrameBufferStage **ECBase::ECDynArray<Renderer::FrameBufferStage *>::DataOrNull();

// From src/Rendering/0x004558F0_Renderer_LoadFrameBufferEffects.cpp

namespace Renderer
{
void __cdecl ProcessFBEffectRequests();

}

// From src/Rendering/0x00455980_Renderer_ParseFBEffectEvent.cpp
// Candidate for 0x00455980 Renderer::ParseFBEffectEvent.

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

typedef std::map<ECBase::ECString, Multithreading::SynchSafePointer<int> > SharedTargetMap;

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

extern SmartData::TokenManager *g_tokenManager;

template __declspec(noinline) void ECBase::PoolString::reserve(ECBase::PoolString::size_type);

typedef std::wstring WideString;

namespace Gff4
{
__declspec(noinline) void *ReadStringPtrAt(void *base, int offset);

__declspec(noinline) float ReadFloat(void *base, int fieldOffset);

} // namespace Gff4

#undef FindResource

namespace SpeedTree
{
void SetCameraAndLodFactor(Renderer::ICameraInternal *camera);

}

namespace Renderer
{
void ReleaseRenderTargets(unsigned char release);

extern ECBase::ECDynArray<ECBase::ECString> s_loadedFBEffectFileNames;

bool IsFBEffectFileLoaded(ECBase::ECString *name);

class FrameBufferResource;

FrameBufferResource *CreateFrameBufferResource(const wchar_t *name, int kind);

class ObjectNodeLightReference;

void *__cdecl GetViewState();

} // namespace Renderer

namespace Graphics
{
class MaterialPass;

}

extern Graphics::MaterialPass *g_lastAppliedMaterialPass;

extern unsigned char g_rendererSceneEnabled;

extern unsigned int g_multisampleRequest;

extern unsigned int g_multisampleLimit;

static __forceinline Graphics::RenderTarget **BoundSlot(unsigned i)
{
    if (!(i < Renderer::s_boundTargets.Size()))
    {
        return &FixedArray<Graphics::RenderTarget *>::s_default;
    }
    return reinterpret_cast<Graphics::RenderTarget **>(Renderer::s_boundTargets.Data()) + i;
}

// FUNCTION: 0x004558F0
int __cdecl Renderer::LoadFrameBufferEffects(const ECBase::ECString &fileName, void *effectsOut)
{
    int result = FrameBufferEffect::LoadEffectFile(fileName,
                                                   *static_cast<ECBase::ECDynArray<FrameBufferEffect *> *>(effectsOut));
    ProcessFBEffectRequests();
    return result;
}

// From src/Rendering/0x00458B10_Renderer_FrameBufferEffects_Startup.cpp
// The names reach their callees as const ECString& temporaries (a named local
// adds a /GS buffer cookie).

extern Renderer::FrameBufferEffects g_loadedFrameBufferEffects;

extern Renderer::FrameBufferEffects g_screenFrameBufferEffects;

extern ECBase::ECDynArray<void *> g_autoClearResources;
