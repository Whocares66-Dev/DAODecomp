// The original translation unit of the object 0x0045D2F0..0x0045D3C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include <wchar.h>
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
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FrameBufferEffect.h"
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

namespace Renderer
{
extern unsigned char g_readCinematicsElements;

}

// From src/Rendering/0x00455D50_Renderer_CacheFrameParameters.cpp
// Candidate for 0x00455D50 Renderer::CacheFrameParameters.

extern float g_sceneFocalPlane;

namespace Renderer
{
extern float g_effectDeltaTime;

void CacheFrameParameters();

} // namespace Renderer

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

void SetRenderTarget(void *target, int slot);

void BindMainRenderTarget(unsigned char flag);

void *GetColorCurveTextureRef(void);

void __cdecl SetRenderTarget(void *view, unsigned int slot);

void __cdecl ClearAuxRenderTargets(void);

void QueueFBEffectRequest(int owner, const ECBase::ECString &file, const ECBase::ECString &effect);

} // namespace Renderer

namespace std
{
template <> void vector<void *>::push_back(void *const &value);

}

namespace Renderer
{
void AddClearedResource(void *effect);

}

// From src/Rendering/0x00458190_Renderer_LoadFBEffectFileByName.cpp
#pragma inline_depth(0)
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

// From src/Rendering/0x00458E90_Renderer_SetMultisampleRequest.cpp
// Candidate for 0x00458E90 Renderer::SetMultisampleRequest.

extern unsigned int g_multisampleRequest;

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

// FUNCTION: 0x0045D2F0
bool __cdecl BindTargetToFilter(void *filter, void *target, wchar_t *param)
{
    FBRenderTargetResource *resource = static_cast<FBRenderTargetResource *>(target);
    if (filter && resource && resource->dirty && param && resource->kind == 0)
    {
        ECBase::ECString s(param);
        FrameBufferFilter *f = (FrameBufferFilter *)filter;
        if (f->GetTextureParameter(&s) != 0)
        {
        }
        else
        {
            f->SetTextureParameter(&s, &resource->textureHandle);
            return true;
        }
    }
    return false;
}

} // namespace Renderer

// From src/Rendering/0x00472580_Renderer_StripHashComment.cpp
#pragma intrinsic(wcslen)

namespace Renderer
{
bool __stdcall StripHashComment(wchar_t *text);
}
