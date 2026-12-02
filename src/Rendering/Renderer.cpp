// The original translation unit of the object 0x00461990..0x00461B30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Multithreading/Mutex.h"
#include "Graphics/GraphicsDriver.h"
#include "Renderer/SubmissionQueueNULL.h"
#include "Renderer/IUmbraRenderer.h"
#include "Renderer/EclipseUmbraServices.h"
#include "Renderer/EclipseToolsetUmbraServices.h"
#include "Umbra/Library.h"
#include "Graphics/RenderTarget.h"
#include "Graphics/Texture.h"
#include "General/SafePointer.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "FixedArray.h"
#include "VC8StringOperations.h"
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBBackbufferResource.h"
#include "Renderer/FBEclipseResource.h"
#include "Renderer/FBTextureResource.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Console/Console.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/Font.h"
#include "Renderer/MoviePlayerInternal.h"
#include "Renderer/Renderer.h"
#include "TexManager/TextureManager.h"
#include "EclipseGame.h"
#include "Renderer/ICameraInternal.h"
#include "Renderer/RenderContext.h"
#include "SpeedTree.h"
#include "Renderer/ShaderParameter.h"
#include "Graphics/MaterialManager.h"
#include "Physics/DebugLineBatch.h"
#include "Physics/PhysicsManager.h"
#include "CClientOptions.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Gff4/ValueRef.h"
#include "Math/VectorUA4f.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferEffects.h"
#undef FindResource

namespace SpeedTree
{
void SetCameraAndLodFactor(Renderer::ICameraInternal *camera);

}

template <> std::vector<Renderer::ShaderParameter>::vector(size_type);

template <> std::vector<Renderer::ShaderParameter>::~vector();

namespace Renderer
{
void ReleaseRenderTargets(unsigned char release);

extern ECBase::ECDynArray<ECBase::ECString> s_loadedFBEffectFileNames;

bool IsFBEffectFileLoaded(ECBase::ECString *name);

void *__cdecl CreateFrameBufferResource(const wchar_t *name, int kind);

class ObjectNodeLightReference;

void *__cdecl GetViewState();

} // namespace Renderer

namespace Graphics
{
class MaterialPass;

}

extern Graphics::MaterialPass * g_lastAppliedMaterialPass;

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

static __forceinline void InitializeClearColor(Renderer::ClearColor &color)
{
    color.r = 0.0f;
    color.g = 0.0f;
    color.b = 0.0f;
    color.a = 1.0f;
}

extern CClientOptions *g_ClientOptions;

extern bool g_lowEndHardwareMode;

void SetGraphicsDetailLevel(int level);

namespace Renderer
{
void SetLowEndHardwareMode(bool lowEnd);

}

extern unsigned char g_textureManagerCreated;

extern int g_textureQuality;

namespace Renderer
{
FrameBufferEffect *FindFrameBufferEffect(const ECBase::ECString &name);

void QueueFBEffectRequest(FrameBufferEffect *owner, const ECBase::ECString &file, const ECBase::ECString &effect);

void ProcessFBEffectRequests();

void SetDepthPassColorWrite(unsigned char enable);

void SelectDepthPath();

} // namespace Renderer

extern Renderer::RenderContext g_viewState;

extern bool g_umbraInitialized;

extern bool g_umbraDrawDisabled;

extern Renderer::IUmbraRenderer *g_pUmbraRenderer;

extern Renderer::EclipseUmbraServices *g_umbraServices;

namespace Renderer
{
extern SubmissionQueueNULL *g_umbraSubmissionQueue;

extern bool g_umbraSkippedForMultiGpu;

void InitUmbra(bool toolset);

void ShutdownUmbra();

} // namespace Renderer

// FUNCTION: 0x00461990
void *__cdecl Renderer::CreateFrameBufferResource(const wchar_t *name, int kind)
{
    void *pvVar2 = 0;
    if (name != 0)
    {
        ECBase::ECString s(name);
        switch (kind)
        {
        case 0: {
            FBRenderTargetResource *r = new FBRenderTargetResource(s);
            pvVar2 = r;
            break;
        }
        case 2: {
            FBTextureResource *r = new FBTextureResource(s);
            pvVar2 = r;
            break;
        }
        case 3: {
            FBFloat32Resource *r = new FBFloat32Resource(s);
            pvVar2 = r;
            break;
        }
        case 4: {
            FBVector4fResource *r = new FBVector4fResource(s);
            pvVar2 = r;
            break;
        }
        case 5: {
            FBEclipseResource *r = new FBEclipseResource(s);
            pvVar2 = r;
            break;
        }
        case 1: {
            FBBackbufferResource *r = new FBBackbufferResource(s, 1);
            pvVar2 = r;
            break;
        }
        }
    }
    return pvVar2;
}

namespace Renderer
{
typedef General::SafePointer<ObjectNodeLightReference> LightReference;

}

#include <windows.h>
// Keep the request header's original string layout isolated from the STL.
#include <Renderer/FBEffectRequest.h>

template <class T> static __forceinline void AddUnique(ECBase::ECDynArray<T> *entries, const T &value)
{
    if (entries->IndexOf(value) == -1)
        entries->push_back(value);
}

namespace Renderer
{
void __cdecl ApplyFBEffectRequestToLoaded(FBEffectRequest *request);

}

template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

namespace Renderer
{
void __cdecl MergeLoadedFBEffects(FBEffectRequest *request, ECBase::ECDynArray<FrameBufferEffect *> *effects);

static __forceinline const ShaderParameter &ScreenshotAt(const ShaderParameterList &queue, unsigned index)
{
    if (index < queue.size())
        return queue[index];
    return VectorAtOrEmpty<ShaderParameter>::s_default;
}

static __forceinline void SaveRenderTarget(Renderer *renderer, Graphics::GraphicsDriver *driver, unsigned i,
                                           const ECBase::ECString &name)
{
    driver->SaveToFileOther(renderer->GetRenderTarget(), name, ScreenshotAt(renderer->vec2C, i).imageFormat,
                            ScreenshotAt(renderer->vec2C, i).crop, ScreenshotAt(renderer->vec2C, i).imageInfo);
}

} // namespace Renderer
