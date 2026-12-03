// The original translation unit of the object 0x00455910..0x00456000 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FBIDumpRenderTarget.h"
#include "Renderer/FBEffectBuilderXML2.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBIRunSemantic.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/SubmissionQueueProgram.h"
#include <wchar.h>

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

static __forceinline Renderer::FrameBufferResource *FindResourceByName(Renderer::FrameBufferEffect *effect,
                                                                       const ECBase::ECString &name)
{
    return effect->FindResource(&name);
}

#include "Stub.h"
#include "Multithreading/Mutex.h"
#include "FixedArray.h"
#include <windows.h>
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)
#include "Graphics/RenderTarget.h"     // verified class header (tools/adopt.py)
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Renderer/FBEffectRequest.h" // verified class header (tools/adopt.py)
#include <vector>
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "CClientOptions.h"
#include "Graphics/MaterialStateManager.h"
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Renderer/Renderer.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"

// From src/Rendering/0x004558F0_Renderer_LoadFrameBufferEffects.cpp

namespace Renderer
{
void __cdecl ProcessFBEffectRequests();

}

// From src/Rendering/0x00455980_Renderer_ParseFBEffectEvent.cpp
// Candidate for 0x00455980 Renderer::ParseFBEffectEvent.

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

#include "Renderer/VertexStreamList.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/FrameBufferResource.h"
#include <algorithm>
#include "TexManager/TextureManager.h"
#include "SmartData/TokenManager.h"
#include "Renderer/ICameraInternal.h"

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

#include "SmartData/Attribute.h"
#include "SmartData/MemberIterator.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/TokenPath.h"
#include "SmartData/IAttribute.h"
#include "ECBase/ECDynArray.h"

extern SmartData::TokenManager *g_tokenManager;

template __declspec(noinline) void ECBase::PoolString::reserve(ECBase::PoolString::size_type);

#include "Gff4/Field.h"
#include "Gff4/ListReader.h"
#include "Gff4/ValueRef.h"
#include <string>
#include <intrin.h>
#include <xmmintrin.h>

typedef std::wstring WideString;

namespace Gff4
{
__declspec(noinline) void *ReadStringPtrAt(void *base, int offset);

__declspec(noinline) float ReadFloat(void *base, int fieldOffset);

} // namespace Gff4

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

void *__cdecl CreateFrameBufferResource(const wchar_t *name, int kind);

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

static __forceinline void InitializeClearColor(Renderer::ClearColor &color)
{
    color.r = 0.0f;
    color.g = 0.0f;
    color.b = 0.0f;
    color.a = 1.0f;
}

// FUNCTION: 0x00455910
Renderer::FrameBufferEffect *Renderer::FrameBufferEffect::Create(const wchar_t *name)
{
    return new FrameBufferEffect(name);
}

namespace Renderer
{
bool __cdecl FBParseDump(FrameBufferFilter *filter, FrameBufferEffect *effect);

bool __cdecl FBParseAssignment(wchar_t *name, FrameBufferFilter *filter, FrameBufferEffect *effect);

bool __cdecl FBParseCopy(FrameBufferFilter *filter, FrameBufferEffect *effect);

bool __cdecl FBParseBind(FrameBufferFilter *filter, FrameBufferEffect *effect);

bool __cdecl FBParseFilterLine(FrameBufferEffect *effect, FrameBufferFilter *filter, wchar_t *line);

} // namespace Renderer

typedef WStringMap<Renderer::FrameBufferResource *> RMap;

// Begin with the empty case first (the branch order here: jne to the begin()
// path).
static __forceinline void BeginE(RMap &m, RMap::Iterator &it)
{
    if (m.map.empty())
        it.valid = false;
    else
    {
        it.it = m.map.begin();
        it.valid = true;
    }
}

// FUNCTION: 0x00455980
int __cdecl ParseFBEffectEvent(void *eventName)
{
    if (eventName != 0)
    {
        if (_wcsicmp((const wchar_t *)eventName, L"start") == 0)
            return 0;
        if (_wcsicmp((const wchar_t *)eventName, L"stop") == 0)
            return 1;
        if (_wcsicmp((const wchar_t *)eventName, L"beginframe") == 0)
            return 2;
        if (_wcsicmp((const wchar_t *)eventName, L"endframe") == 0)
            return 3;
        if (_wcsicmp((const wchar_t *)eventName, L"staticgeomend") == 0)
            return 6;
        if (_wcsicmp((const wchar_t *)eventName, L"staticgeomstart") == 0)
            return 5;
        if (_wcsicmp((const wchar_t *)eventName, L"userdefined") == 0)
            return 10;
        if (_wcsicmp((const wchar_t *)eventName, L"motiongeometrystart") == 0)
            return 7;
        if (_wcsicmp((const wchar_t *)eventName, L"motiongeometryend") == 0)
            return 8;
        if (_wcsicmp((const wchar_t *)eventName, L"distortionmaskend") == 0)
            return 9;
        if (_wcsicmp((const wchar_t *)eventName, L"staticgeom_end") == 0)
            return 6;
        if (_wcsicmp((const wchar_t *)eventName, L"staticgeom_start") == 0)
            return 5;
    }
    return 0xb;
}

// FUNCTION: 0x00455AC0
void *__cdecl Renderer::GetPreallocatedResource(int index)
{
    void *r = 0;
    if (index > 0 && (unsigned)index <= 1)
        r = ::Renderer::FrameBufferEffects::s_preallocatedResources[index - 1];
    return r;
}

// FUNCTION: 0x00455AE0
void Renderer::SetEffectPassFlag()
{
    if (g_effectPassFlag == false)
    {
        g_effectPassFlag = true;
    }
}

// FUNCTION: 0x00455B00
void Renderer::ClearEffectPassFlag(void)
{
    if (g_effectPassFlag)
    {
        g_effectPassFlag = false;
    }
}

namespace Renderer
{
extern unsigned char g_readCinematicsElements;

// FUNCTION: 0x00455B20
void __cdecl SetFlag_0xC1E8B7(unsigned char value)
{
    g_readCinematicsElements = value;
}

} // namespace Renderer

// From src/Data/0x00455BF0_SmartData_TokenManager_Get.cpp
// FUNCTION: 0x00455BF0
SmartData::TokenManager *SmartData::TokenManager::Get()
{
    if (g_tokenManager == 0)
    {
        g_tokenManager = new TokenManager();
    }
    return g_tokenManager;
}

// The header's inline RegisterToken, emitted out of line as the exe has it.
#pragma inline_depth(0)

void dao_emit_RegisterToken(SmartData::TokenManager *manager, const ECBase::ECString &name,
                            SmartData::SmartObject *object);

#pragma inline_depth()

// From src/Rendering/0x00455C70_Renderer_FBEffectRequest_FBEffectRequest.cpp
// FUNCTION: 0x00455C70
Renderer::FBEffectRequest::FBEffectRequest(int owner, const ECBase::ECString &file, const ECBase::ECString &effect)
{
    this->owner = owner;
    this->file = file;
    this->effect = effect;
}

// From src/Resources/0x00455CF0_Gff4_StructReader_GetValueRefById.cpp
// FUNCTION: 0x00455CF0
void *Gff4::StructReader::GetValueRefById(void *out, unsigned int fieldId)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    unsigned int *tw = GetFieldTypeWord(&fieldId, f);
    unsigned int t = *tw;
    unsigned int raw = GetFieldRawDword(f);
    unsigned int *o = (unsigned int *)out;
    o[0] = (unsigned int)image;
    o[1] = imageSize;
    o[2] = raw;
    o[3] = t;
    return out;
}

// From src/Rendering/0x00455D50_Renderer_CacheFrameParameters.cpp
// Candidate for 0x00455D50 Renderer::CacheFrameParameters.

extern float g_sceneFocalPlane;

namespace Renderer
{
extern float g_effectDeltaTime;

void CacheFrameParameters();

} // namespace Renderer

// FUNCTION: 0x00455D50
void Renderer::CacheFrameParameters()
{
    Graphics::ICamera *cam = static_cast<Graphics::ICamera *>(g_graphics->GetCurrentScene()->GetCamera());
    if (cam != 0)
    {
        g_sceneFocalPlane = cam->GetFar();
        g_effectDeltaTime = g_graphics->frameSeconds;
        return;
    }
    g_effectDeltaTime = g_graphics->frameSeconds;
}

// From src/Rendering/0x00455DA0_Renderer_SetRenderTarget.cpp
extern Multithreading::Mutex g_renderTargetMutex;

namespace Renderer
{
extern FixedArray<unsigned int> s_boundTargets; // 0x00C1E8D0: the target bound in each of the 5 slots

void SetRenderTarget(void *view, unsigned int slot);

static __forceinline Graphics::RenderTarget **SlotRef(unsigned int slot)
{
    Graphics::RenderTarget **p = &FixedArray<Graphics::RenderTarget *>::s_default;
    if (slot < s_boundTargets.Size())
    {
        p = (Graphics::RenderTarget **)&s_boundTargets.Data()[slot];
    }
    return p;
}

} // namespace Renderer

// FUNCTION: 0x00455DA0
void Renderer::SetRenderTarget(void *view, unsigned int slot)
{
    if (slot < 5)
    {
        Multithreading::ScopedLock lock(&g_renderTargetMutex, false);
        lock.Lock(-1);
        if (*SlotRef(slot) != (Graphics::RenderTarget *)view &&
            (view == 0 || (((Graphics::RenderTarget *)view)->flags & 0x100) == 0))
        {
            if (*SlotRef(slot) != 0)
            {
                (*SlotRef(slot))->MarkUnbound();
            }
            Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
            Graphics::RenderTarget **w;
            if (slot >= s_boundTargets.Size())
            {
                w = &FixedArray<Graphics::RenderTarget *>::s_default;
            }
            else
            {
                w = (Graphics::RenderTarget **)&s_boundTargets.Data()[slot];
            }
            *w = (Graphics::RenderTarget *)view;
            lock.Unlock();
            if (view != 0)
            {
                drv->SetRenderTargetTexture((Graphics::RenderTarget *)view, slot, 1, 1);
            }
            else
            {
                drv->UnbindRenderTarget(slot);
            }
        }
    }
}

namespace Renderer
{
void SetRenderTarget(void *target, int slot);

void BindMainRenderTarget(unsigned char flag);

void *GetColorCurveTextureRef(void);

void __cdecl SetRenderTarget(void *view, unsigned int slot);

void __cdecl ClearAuxRenderTargets(void);

void QueueFBEffectRequest(int owner, const ECBase::ECString &file, const ECBase::ECString &effect);

void AddClearedResource(void *effect);

} // namespace Renderer

#define __forceinline __declspec(noinline)
#define throw(x)
#undef __forceinline
#undef throw

extern ECBase::ECString g_emptyString;

namespace Renderer
{
void __cdecl QueueFBEffectRequest(void *owner, void *file, void *effect);

void __cdecl LoadFBEffectFileByName(void *fileName);

} // namespace Renderer

// From src/Rendering/0x004590B0_Renderer_AutoDetectVideoSettings.cpp
// Candidate for 0x004590B0 Renderer::AutoDetectVideoSettings.

class OptionValue
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(int value);
};

class BoolOptionValue
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(bool value);
};

extern CClientOptions *g_ClientOptions;

extern CClientOptions *g_ClientOptionsDefaults;

void __cdecl SetTextureQuality(int level);

void __cdecl SetGraphicsDetailLevel(int level);

namespace Renderer
{
void __cdecl AutoDetectVideoSettings();

void ReleaseDriverManagerObject();

} // namespace Renderer

// From src/Rendering/0x00459660_Renderer_ResolveCamera.cpp
class SceneNode
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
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
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual int GetNodeKind();
    void *camera; // 0x04
};

namespace Renderer
{
void *ResolveCamera(void *node);

}

// From src/Rendering/0x0045C190_Renderer_SetDepthPassColorWrite.cpp
extern unsigned char g_depthPassColorWrite;

namespace Renderer
{
void __cdecl SetDepthPassColorWrite(unsigned char enable);

}

// From src/Rendering/0x00472580_Renderer_StripHashComment.cpp
#pragma intrinsic(wcslen)

namespace Renderer
{
bool __stdcall StripHashComment(wchar_t *text);

}

// FUNCTION: 0x00455EC0
void __cdecl Renderer::ReleaseRenderTargets(unsigned char release)
{
    g_renderTargetMutex.Lock(-1);
    unsigned i = 0;
    do
    {
        if (*BoundSlot(i) != 0 && release != 0)
        {
            (*BoundSlot(i))->MarkUnbound();
        }
        Graphics::RenderTarget **p = BoundSlot(i);
        i = i + 1;
        *p = 0;
    } while (i < 5);
    g_renderTargetMutex.Unlock();
}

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

typedef General::SafePointer<ObjectNodeLightReference> LightReference;

} // namespace Renderer

template <class T> static __forceinline void AddUnique(ECBase::ECDynArray<T> *entries, const T &value)
{
    if (entries->IndexOf(value) == -1)
        entries->push_back(value);
}

namespace Renderer
{
void __cdecl ApplyFBEffectRequestToLoaded(FBEffectRequest *request);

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

namespace Renderer
{
// FUNCTION: 0x00455F50
void FrameBufferEffects::ForgetBoundTarget(void *target)
{
    Multithreading::ScopedLock lock(&g_renderTargetMutex, false);
    unsigned int i = 0;
    void **p = (void **)::Renderer::s_boundTargets.data;
    void **base = (void **)::Renderer::s_boundTargets.data;
    for (; i < 5; ++i, ++p)
    {
        void **cur = (void **)&FixedArray<Graphics::RenderTarget *>::s_default;
        if (i < ::Renderer::s_boundTargets.count)
        {
            cur = p;
        }
        if (*cur == target)
        {
            void **out;
            if (i >= ::Renderer::s_boundTargets.count)
            {
                out = (void **)&FixedArray<Graphics::RenderTarget *>::s_default;
            }
            else
            {
                out = base + i;
            }
            *out = 0;
            return;
        }
    }
}

} // namespace Renderer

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
