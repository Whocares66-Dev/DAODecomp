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

} // namespace Renderer

// From src/Rendering/0x00455980_Renderer_ParseFBEffectEvent.cpp
// Candidate for 0x00455980 Renderer::ParseFBEffectEvent.

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

// From src/Rendering/0x00455AE0_Renderer_SetEffectPassFlag.cpp
// Candidate for 0x00455AE0 Renderer::SetEffectPassFlag.

// From src/Rendering/0x00455B00_Renderer_ClearEffectPassFlag.cpp
// Candidate for 0x00455B00 Renderer::ClearEffectPassFlag.

// From src/Rendering/0x00455B20_Renderer_SetFlag_0xC1E8B7.cpp
// Candidate for 0x00455B20 Renderer::SetFlag_0xC1E8B7. Check: python
// tools/daocheck.py <this file> Put the declarations it needs above (classes,
// callees, globals), then the function.

namespace Renderer
{

extern unsigned char g_readCinematicsElements;

} // namespace Renderer

// From src/Rendering/0x00455D50_Renderer_CacheFrameParameters.cpp
// Candidate for 0x00455D50 Renderer::CacheFrameParameters.

extern float g_sceneFocalPlane;

namespace Renderer
{
float g_effectDeltaTime;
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
} // namespace Renderer

// From src/Rendering/0x00456000_Renderer_BindMainRenderTarget.cpp
// Candidate for 0x00456000 Renderer::BindMainRenderTarget.

namespace Renderer
{
void SetRenderTarget(void *target, int slot);
void BindMainRenderTarget(unsigned char flag);
} // namespace Renderer

// From src/Rendering/0x004560D0_Renderer_GetColorCurveTextureRef.cpp
// Candidate for 0x004560D0 Renderer::GetColorCurveTextureRef.

namespace Renderer
{

void *GetColorCurveTextureRef(void);

} // namespace Renderer

// From src/Rendering/0x00456260_Renderer_ClearAuxRenderTargets.cpp
// Candidate for 0x00456260 Renderer::ClearAuxRenderTargets.

namespace Renderer
{

void __cdecl SetRenderTarget(void *view, unsigned int slot);

void __cdecl ClearAuxRenderTargets(void);

void __cdecl ClearAuxRenderTargets(void);

} // namespace Renderer

// From src/Rendering/0x00457AA0_Renderer_QueueFBEffectRequest.cpp
namespace Renderer
{
void QueueFBEffectRequest(int owner, const ECBase::ECString &file, const ECBase::ECString &effect);
} // namespace Renderer

// From src/Rendering/0x00457B30_Renderer_AddClearedResource.cpp
// Candidate for 0x00457B30 Renderer::AddClearedResource. Check: python
// tools/daocheck.py <this file> Put the declarations it needs above (classes,
// callees, globals), then the function.

// the exe calls push_back out of line (0x0049D170, one folded body for 4-byte
// elements)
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
void __cdecl ProcessFBEffectRequests();
void __cdecl QueueFBEffectRequest(void *owner, void *file, void *effect);
void __cdecl LoadFBEffectFileByName(void *fileName);
} // namespace Renderer

// From src/Rendering/0x00458E90_Renderer_SetMultisampleRequest.cpp
// Candidate for 0x00458E90 Renderer::SetMultisampleRequest.

extern unsigned int g_multisampleRequest;

namespace Renderer
{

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
}

// From src/Rendering/0x004593C0_Renderer_ReleaseDriverManagerObject.cpp
namespace Renderer
{
void ReleaseDriverManagerObject();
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

// From src/Rendering/0x004597B0_Renderer_SetClearColor.cpp
// Candidate for 0x004597B0 Renderer::SetClearColor.

// From src/Rendering/0x0045C190_Renderer_SetDepthPassColorWrite.cpp
unsigned char g_depthPassColorWrite = 1;

namespace Renderer
{
void __cdecl SetDepthPassColorWrite(unsigned char enable);
}

// From src/Rendering/0x0045D2F0_Renderer_BindTargetToFilter.cpp
namespace Renderer
{
} // namespace Renderer

// From src/Rendering/0x00472580_Renderer_StripHashComment.cpp
#pragma intrinsic(wcslen)

namespace Renderer
{
bool __stdcall StripHashComment(wchar_t *text);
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
