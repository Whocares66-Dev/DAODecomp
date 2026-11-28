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

// From src/Rendering/0x004558F0_Renderer_LoadFrameBufferEffects.cpp
namespace Renderer
{

void __cdecl ProcessFBEffectRequests();

class FrameBufferEffect
{
  public:
    static int __cdecl LoadEffectFile(void *fileName, void *effectsOut);
};

int __cdecl LoadFrameBufferEffects(void *fileName, void *effectsOut);

} // namespace Renderer

// FUNCTION: 0x004558F0
int __cdecl Renderer::LoadFrameBufferEffects(void *fileName, void *effectsOut)
{
    int result = Renderer::FrameBufferEffect::LoadEffectFile(fileName, effectsOut);
    Renderer::ProcessFBEffectRequests();
    return result;
}

// From src/Rendering/0x00455980_Renderer_ParseFBEffectEvent.cpp
// Candidate for 0x00455980 Renderer::ParseFBEffectEvent.

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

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

// From src/Rendering/0x00455AE0_Renderer_SetEffectPassFlag.cpp
// Candidate for 0x00455AE0 Renderer::SetEffectPassFlag.

namespace Renderer
{
extern bool g_effectPassFlag;
void SetEffectPassFlag();
} // namespace Renderer

// FUNCTION: 0x00455AE0
void Renderer::SetEffectPassFlag()
{
    if (g_effectPassFlag == false)
    {
        g_effectPassFlag = true;
    }
}

// From src/Rendering/0x00455B00_Renderer_ClearEffectPassFlag.cpp
// Candidate for 0x00455B00 Renderer::ClearEffectPassFlag.

namespace Renderer
{
extern bool g_effectPassFlag;
void ClearEffectPassFlag();
} // namespace Renderer

// FUNCTION: 0x00455B00
void Renderer::ClearEffectPassFlag(void)
{
    if (g_effectPassFlag)
    {
        g_effectPassFlag = false;
    }
}

// From src/Rendering/0x00455B20_Renderer_SetFlag_0xC1E8B7.cpp
// Candidate for 0x00455B20 Renderer::SetFlag_0xC1E8B7. Check: python
// tools/daocheck.py <this file> Put the declarations it needs above (classes,
// callees, globals), then the function.

namespace Renderer
{

extern unsigned char g_readCinematicsElements;

// FUNCTION: 0x00455B20
void __cdecl SetFlag_0xC1E8B7(unsigned char value)
{
    g_readCinematicsElements = value;
}

} // namespace Renderer

// From src/Rendering/0x00455D50_Renderer_CacheFrameParameters.cpp
// Candidate for 0x00455D50 Renderer::CacheFrameParameters.

class Camera
{
  public:
    virtual void unkSlot00();
    virtual void unkSlot01();
    virtual void unkSlot02();
    virtual void unkSlot03();
    virtual void unkSlot04();
    virtual void unkSlot05();
    virtual void unkSlot06();
    virtual void unkSlot07();
    virtual void unkSlot08();
    virtual void unkSlot09();
    virtual void unkSlot0A();
    virtual void unkSlot0B();
    virtual void unkSlot0C();
    virtual void unkSlot0D();
    virtual void unkSlot0E();
    virtual void unkSlot0F();
    virtual float GetFarPlane();
};

class GraphicsDevice
{
  public:
    virtual void unkSlot00();
    virtual void unkSlot01();
    virtual void unkSlot02();
    virtual void unkSlot03();
    virtual void unkSlot04();
    virtual void unkSlot05();
    virtual void unkSlot06();
    virtual void unkSlot07();
    virtual void unkSlot08();
    virtual Stub *GetSubobject();
    char pad0[0x3c - 0x08 + 4];
    float frameDeltaTime; // 0x3C
};

extern GraphicsDevice *g_graphics;
extern float g_sceneFocalPlane;

namespace Renderer
{
extern float g_effectDeltaTime;
void CacheFrameParameters();
} // namespace Renderer

// FUNCTION: 0x00455D50
void Renderer::CacheFrameParameters()
{
    Stub *s = g_graphics->GetSubobject();
    Camera *cam = ((Camera *)(s->GetDword_0xC0()));
    if (cam != 0)
    {
        g_sceneFocalPlane = cam->GetFarPlane();
        g_effectDeltaTime = g_graphics->frameDeltaTime;
        return;
    }
    g_effectDeltaTime = g_graphics->frameDeltaTime;
}

// From src/Rendering/0x00455DA0_Renderer_SetRenderTarget.cpp
namespace Graphics
{
void *__cdecl GetCurrentDriver();
}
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

// From src/Rendering/0x00456000_Renderer_BindMainRenderTarget.cpp
// Candidate for 0x00456000 Renderer::BindMainRenderTarget.

namespace Renderer
{
class RenderTarget
{
  public:
    int pad0[0x10 / 4];
    int handle; // 0x10
};
void SetRenderTarget(void *target, int slot);
void BindMainRenderTarget(unsigned char flag);
} // namespace Renderer

extern Renderer::RenderTarget *g_mainRenderTarget;

// FUNCTION: 0x00456000
void __cdecl Renderer::BindMainRenderTarget(unsigned char flag)
{
    SetRenderTarget(g_mainRenderTarget, 0);
    if (flag != 0)
    {
        int handle = g_mainRenderTarget->handle;
        D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
        dev->ApplyViewport((void *)handle);
    }
}

// From src/Rendering/0x004560D0_Renderer_GetColorCurveTextureRef.cpp
// Candidate for 0x004560D0 Renderer::GetColorCurveTextureRef.

namespace Renderer
{

extern int g_areaColorCurveTexture;
extern int g_defaultColorCurveTexture;

void *GetColorCurveTextureRef(void);

} // namespace Renderer

// FUNCTION: 0x004560D0
void *Renderer::GetColorCurveTextureRef(void)
{
    void *p = &g_defaultColorCurveTexture;
    if (g_areaColorCurveTexture != 0)
    {
        p = &g_areaColorCurveTexture;
    }
    return p;
}

// From src/Rendering/0x00456260_Renderer_ClearAuxRenderTargets.cpp
// Candidate for 0x00456260 Renderer::ClearAuxRenderTargets.

namespace Renderer
{

void __cdecl SetRenderTarget(void *view, unsigned int slot);

void __cdecl ClearAuxRenderTargets(void);

// FUNCTION: 0x00456260
void __cdecl ClearAuxRenderTargets(void)
{
    unsigned int slot = 1;
    do
    {
        SetRenderTarget(0, slot);
        slot = slot + 1;
    } while (slot < 5);
}

} // namespace Renderer

// From src/Rendering/0x00457AA0_Renderer_QueueFBEffectRequest.cpp
namespace Renderer
{
extern std::vector<unsigned int> *s_pendingFBEffectRequests;
void QueueFBEffectRequest(int owner, const ECBase::ECString &file, const ECBase::ECString &effect);
} // namespace Renderer

// FUNCTION: 0x00457AA0
void Renderer::QueueFBEffectRequest(int owner, const ECBase::ECString &file, const ECBase::ECString &effect)
{
    Renderer::FBEffectRequest *p = new Renderer::FBEffectRequest(owner, file, effect);
    s_pendingFBEffectRequests->push_back((unsigned int)p);
}

// From src/Rendering/0x00457B30_Renderer_AddClearedResource.cpp
// Candidate for 0x00457B30 Renderer::AddClearedResource. Check: python
// tools/daocheck.py <this file> Put the declarations it needs above (classes,
// callees, globals), then the function.

extern std::vector<unsigned int> g_autoClearResources;

namespace Renderer
{
void AddClearedResource(void *effect);
}

// FUNCTION: 0x00457B30
void Renderer::AddClearedResource(void *effect)
{
    g_autoClearResources.push_back(*reinterpret_cast<const unsigned int *>(&effect));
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
void __cdecl ProcessFBEffectRequests();
void __cdecl QueueFBEffectRequest(void *owner, void *file, void *effect);
void __cdecl LoadFBEffectFileByName(void *fileName);
} // namespace Renderer

// FUNCTION: 0x00458190
void __cdecl Renderer::LoadFBEffectFileByName(void *fileName)
{
    bool isDefault = ((ECBase::ECString *)fileName)->operator==(g_emptyString);
    ECBase::ECString copy(isDefault ? (const ECBase::ECString &)ECBase::ECString(L"da_init")
                                    : *(const ECBase::ECString *)fileName);
    Renderer::QueueFBEffectRequest(0, &copy, &copy);
    Renderer::ProcessFBEffectRequests();
}

// From src/Rendering/0x00458E90_Renderer_SetMultisampleRequest.cpp
// Candidate for 0x00458E90 Renderer::SetMultisampleRequest.

extern int g_multisampleRequest;

namespace Renderer
{

// FUNCTION: 0x00458E90
void SetMultisampleRequest(int level)
{
    if (g_multisampleRequest != level)
    {
        g_multisampleRequest = level;
    }
}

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
extern bool g_frameEffectsEnabled;

void __cdecl SetTextureQuality(int level);
void __cdecl SetGraphicsDetailLevel(int level);

namespace Renderer
{
void __cdecl AutoDetectVideoSettings();
}

// FUNCTION: 0x004590B0
void __cdecl Renderer::AutoDetectVideoSettings()
{
    CClientOptions *g = g_ClientOptions;
    bool apply = true;
    if (g != 0)
    {
        if (g->unk93C)
            apply = false;
        bool fx = true;
        unsigned int mem = D3DDriver::D3DGraphicsDriverManager::Get()->vf24();
        int level;
        int detail;
        if (mem > 0x100)
        {
            level = 2;
            detail = (mem > 0x200) + 2;
        }
        else if (mem < 0x100)
        {
            detail = 0;
            level = 0;
            fx = false;
        }
        else
        {
            detail = 1;
            level = 1;
        }
        if (apply)
        {
            SetTextureQuality(level);
            SetGraphicsDetailLevel(detail);
            g_frameEffectsEnabled = fx;
            g->graphicsDetailLevel.Set(detail);
            g->texturePack.Set(level);
            g->enableFrameBufferEffects.Set(fx);
        }
        CClientOptions *d = g_ClientOptionsDefaults;
        d->graphicsDetailLevel.Set(detail);
        d->texturePack.Set(level);
        d->enableFrameBufferEffects.Set(fx);
        d->antialiasingLevel.Set(false);
    }
}

// From src/Rendering/0x004593C0_Renderer_ReleaseDriverManagerObject.cpp
namespace Renderer
{
void ReleaseDriverManagerObject();
}

// FUNCTION: 0x004593C0
void Renderer::ReleaseDriverManagerObject()
{
    D3DDriver::D3DGraphicsDriverManager::Get()->DestroyDriver();
}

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

// FUNCTION: 0x00459660
void *__cdecl Renderer::ResolveCamera(void *node)
{
    SceneNode *n = (SceneNode *)node;
    void *result = 0;
    if (n != 0)
    {
        if (n->GetNodeKind() != 0 && n->GetNodeKind() != 1)
        {
            if (n->GetNodeKind() == 2)
            {
                result = n->camera;
            }
        }
        else
        {
            result = n;
        }
    }
    return result;
}

// From src/Rendering/0x004597B0_Renderer_SetClearColor.cpp
// Candidate for 0x004597B0 Renderer::SetClearColor.

namespace Renderer
{

class Renderer
{
  public:
    int pad0[0x50 / 4];
    unsigned clearColor[4];

    void SetClearColor(float *rgba);
};

} // namespace Renderer

// FUNCTION: 0x004597B0
void Renderer::Renderer::SetClearColor(float *rgba)
{
    unsigned *src = (unsigned *)rgba;
    clearColor[0] = src[0];
    clearColor[1] = src[1];
    clearColor[2] = src[2];
    clearColor[3] = src[3];
}

// From src/Rendering/0x0045C190_Renderer_SetDepthPassColorWrite.cpp
extern unsigned char g_depthPassColorWrite;

namespace Renderer
{
void __cdecl SetDepthPassColorWrite(unsigned char enable);
}

// FUNCTION: 0x0045C190
void __cdecl Renderer::SetDepthPassColorWrite(unsigned char enable)
{
    if (g_depthPassColorWrite != enable)
    {
        g_depthPassColorWrite = enable;
        static ECBase::ECString s_stateNames[3] = {
            ECBase::ECString(L"DepthPass.sta"),
            ECBase::ECString(L"ColorDepthPass.sta"),
            ECBase::ECString(L"ColorDepthPassTwoSided.sta"),
        };
        ECBase::ECString *name = s_stateNames;
        for (int i = 3; i != 0; name++, --i)
        {
            Multithreading::SynchSafePointer<Graphics::MaterialState> local =
                Graphics::MaterialStateManager::Get()->FindOrLoad((ECBase::ECString *)name);
            if (local.target != 0)
            {
                Graphics::DeviceStatePair *d = local.Get()->FindDeviceState(0x20);
                if (d != 0)
                {
                    d->second = g_depthPassColorWrite ? 0xf : 0;
                }
            }
        }
    }
}

// From src/Rendering/0x0045D2F0_Renderer_BindTargetToFilter.cpp
namespace Renderer
{
// FUNCTION: 0x0045D2F0
bool __cdecl BindTargetToFilter(void *filter, void *target, wchar_t *param)
{
    if (filter && target && ((char *)target)[0x28] && param && *(int *)((char *)target + 4) == 0)
    {
        ECBase::ECString s(param);
        FrameBufferFilter *f = (FrameBufferFilter *)filter;
        if (f->GetTextureParameter(&s) != 0)
        {
        }
        else
        {
            f->SetTextureParameter(&s, (char *)target + 0x58);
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

// FUNCTION: 0x00472580
bool __stdcall Renderer::StripHashComment(wchar_t *text)
{
    if (text != 0)
    {
        if (wcslen(text) != 0)
        {
            wchar_t *hash = wcschr(text, L'#');
            if (hash != 0)
            {
                text[hash - text] = 0;
                bool r = wcslen(text) != 0;
                return r;
            }
            return true;
        }
    }
    return false;
}

// From src/Rendering/0x00A1FAD0_Renderer_MipDownsample2xA8.cpp
namespace Renderer
{
// FUNCTION: 0x00A1FAD0
void __cdecl MipDownsample2xA8(int *width, int *height, unsigned char *pixels)
{
    int w = *width >> 1;
    int h = *height >> 1;
    if (w < 1)
        w = 1;
    if (h < 1)
        h = 1;
    if (w * 2 == *width && h * 2 == *height)
    {
        int y = 0;
        if (y < h)
        {
            unsigned char *row = pixels;
            unsigned char *dst = pixels;
            do
            {
                unsigned char *src = pixels + (y << 1) * *width;
                for (int x = 0; x < w; x++)
                {
                    *dst++ = (unsigned char)((src[*width + 1] + src[1] + src[*width] + src[0]) >> 2);
                    src += 2;
                }
                y++;
                row += w;
                dst = row;
            } while (y < h);
        }
    }
    *width = w;
    *height = h;
}
} // namespace Renderer
