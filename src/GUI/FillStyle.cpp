// The original translation unit of the object 0x00A1FA00..0x00A20640 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/ScaleformRenderer.h"
#include "Renderer/GTextureD3D9Impl.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialShaderManager.h"
#include "Graphics/Texture.h"
#include "Graphics/TextureInternal.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"
#include "ECMemory/ECMemory.h"
#include "Stub.h"
#include <string.h>
#include <math.h>
#include "D3DDriver/D3DViewport.h"
#include <string>

extern bool g_scaleformVertexCacheEnabled;

#include <wchar.h>
#include "Multithreading/Mutex.h"
#include "FixedArray.h"
#include <windows.h>
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)
#include "Graphics/RenderTarget.h"     // verified class header (tools/adopt.py)
#include "Renderer/FBEffectRequest.h"  // verified class header (tools/adopt.py)
#include <vector>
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

void SetRenderTarget(void *target, int slot);

void BindMainRenderTarget(unsigned char flag);

void *GetColorCurveTextureRef(void);

void __cdecl SetRenderTarget(void *view, unsigned int slot);

void __cdecl ClearAuxRenderTargets(void);

void QueueFBEffectRequest(int owner, const ECBase::ECString &file, const ECBase::ECString &effect);

void AddClearedResource(void *effect);

} // namespace Renderer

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

// From src/Rendering/0x004597B0_Renderer_SetClearColor.cpp
// Candidate for 0x004597B0 Renderer::SetClearColor.

// From src/Rendering/0x0045C190_Renderer_SetDepthPassColorWrite.cpp
unsigned char g_depthPassColorWrite = 1;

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

// From src/GUI/0x00A1FA00_Renderer_ScaleformRenderer_BeginFrame.cpp
// FUNCTION: 0x00A1FA00
void Renderer::ScaleformRenderer::BeginFrame()
{
    stencilRef = 0;
    maxStencilRef = 0;
    ((Graphics::GraphicsDriver *)Graphics::GetCurrentDriver())->SetRenderState(0x2e, 0);
    bool b = g_scaleformVertexCacheEnabled;
    if (!b)
    {
        stream.cachedVertexData = 0;
        stream.cachedIndexStream = 0;
    }
    *(volatile int *)&stream.indexBytesUsed = 0;
    *(volatile int *)&stream.vertexBytesUsed = 0;
}

// From src/GUI/0x00A1FA50_Renderer_ScaleformRenderer_SetPixelShader.cpp
// FUNCTION: 0x00A1FA50
void Renderer::ScaleformRenderer::SetPixelShader(int index)
{
    if (index != currentPixelShader)
    {
        currentPixelShader = index;
        driver->SetPixelShader(vertexShaders[index].shader);
    }
}

// From src/GUI/0x00A1FA90_Renderer_ScaleformRenderer_SetVertexShader.cpp
// FUNCTION: 0x00A1FA90
void Renderer::ScaleformRenderer::SetVertexShader(int index)
{
    if (index != currentShader)
    {
        currentShader = index;
        driver->SetVertexShader(shaderSlotsB[index].shader);
    }
}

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

// From src/GUI/0x00A1FBA0_Renderer_ScaleformRenderer_GetRenderCaps.cpp
// FUNCTION: 0x00A1FBA0
bool Renderer::ScaleformRenderer::GetRenderCaps(RenderCaps *caps)
{
    caps->BlendModes = 0x36b;
    caps->VertexFormats = 0x1b;
    caps->CapBits = 0x13304;
    caps->MaxTextureSize = 0x1000;
    return true;
}

// From src/GUI/0x00A1FBD0_Renderer_ScaleformRenderer_EndDisplay.cpp
// FUNCTION: 0x00A1FBD0
void Renderer::ScaleformRenderer::EndDisplay()
{
    if (!renderingToScreen)
    {
        driver->SetRenderState(0x2f, 0);
        driver->SetRenderState(0x32, 0x2e);
    }
}

// From src/GUI/0x00A1FC00_Renderer_ScaleformRenderer_SetCxform.cpp
// FUNCTION: 0x00A1FC00
void Renderer::ScaleformRenderer::SetCxform(const Cxform &cx)
{
    memcpy(&cxform, &cx, 32);
}

// From src/GUI/0x00A1FC20_Renderer_ScaleformRenderer_ApplyBlendMode.cpp
// FUNCTION: 0x00A1FC20
void Renderer::ScaleformRenderer::ApplyBlendMode(int mode)
{
    static int s_blendStates[45] = {46, 12, 13, 46, 12, 13, 46, 12, 13, 46, 16, 8,  46, 12, 13,
                                    50, 12, 9,  49, 12, 9,  46, 12, 13, 46, 12, 9,  48, 12, 9,
                                    46, 12, 13, 46, 14, 15, 46, 8,  9,  46, 12, 13, 46, 12, 13};
    if ((unsigned)mode >= 0xf)
    {
        mode = 0;
    }
    driver->SetRenderState(0x21, s_blendStates[mode * 3]);
    driver->SetRenderState(5, s_blendStates[mode * 3 + 1]);
    driver->SetRenderState(6, s_blendStates[mode * 3 + 2]);
    if (!renderingToScreen)
    {
        return;
    }
    if (mode == 0xc)
    {
        driver->SetRenderState(0x2f, 1);
        driver->SetRenderState(0x30, 0xe);
        driver->SetRenderState(0x31, 8);
        driver->SetRenderState(0x32, 0x2e);
    }
    else if (mode == 0xb)
    {
        driver->SetRenderState(0x2f, 1);
        driver->SetRenderState(0x30, 8);
        driver->SetRenderState(0x31, 9);
        driver->SetRenderState(0x32, 0x2e);
    }
    else
    {
        driver->SetRenderState(0x2f, 0);
    }
}

// From src/GUI/0x00A1FD20_Renderer_ScaleformRenderer_ApplySampleMode.cpp
// FUNCTION: 0x00A1FD20
void Renderer::ScaleformRenderer::ApplySampleMode(int stage, int mode)
{
    int *stageSampleMode = &sampleModeStage0;
    if (stageSampleMode[stage] != mode)
    {
        stageSampleMode[stage] = mode;
        int value = (mode != 0) + 6;
        driver->SetSamplerState(stage, 4, value);
        driver->SetSamplerState(stage, 3, value);
    }
}

// From src/GUI/0x00A1FD70_Renderer_ScaleformRenderer_BeginSubmitMask.cpp
// FUNCTION: 0x00A1FD70
void Renderer::ScaleformRenderer::BeginSubmitMask(SubmitMaskMode mode)
{
    driver->SetRenderState(0x20, 0);
    driver->SetRenderState(0x13, 1);
    driver->SetRenderState(0x19, 0xff);
    driver->SetRenderState(0x14, 0x26);
    driver->SetRenderState(0x15, 0x26);
    switch (mode)
    {
    case Mask_Clear:
        driver->SetRenderState(0x17, 0x21);
        driver->SetRenderState(0x16, 0x28);
        maxStencilRef++;
        stencilRef = maxStencilRef;
        if ((unsigned)maxStencilRef > 0xc8u)
        {
            stencilRef = 1;
            maxStencilRef = 1;
            driver->SetClearStencil(0);
            driver->Clear(4);
        }
        driver->SetRenderState(0x18, stencilRef);
        break;
    case Mask_Increment:
        driver->SetRenderState(0x18, stencilRef);
        driver->SetRenderState(0x17, 0x1c);
        driver->SetRenderState(0x16, 0x2c);
        stencilRef++;
        {
            int a = stencilRef;
            int b = maxStencilRef;
            maxStencilRef = ((unsigned)b > (unsigned)a) ? b : a;
        }
        break;
    case Mask_Decrement:
        driver->SetRenderState(0x18, stencilRef);
        driver->SetRenderState(0x17, 0x1c);
        driver->SetRenderState(0x16, 0x2d);
        stencilRef--;
        break;
    }
}

// From src/GUI/0x00A1FF10_Renderer_ScaleformRenderer_EndSubmitMask.cpp
// FUNCTION: 0x00A1FF10
void Renderer::ScaleformRenderer::EndSubmitMask()
{
    driver->SetRenderState(0x20, 0x0f);
    driver->SetRenderState(0x17, 0x1c);
    driver->SetRenderState(0x16, 0x26);
    driver->SetRenderState(0x18, stencilRef);
    driver->SetRenderState(0x19, 0xff);
}

// From src/GUI/0x00A1FF80_Renderer_ScaleformRenderer_DisableMask.cpp
// FUNCTION: 0x00A1FF80
void Renderer::ScaleformRenderer::DisableMask()
{
    driver->SetRenderState(0x20, 0xf);
    stencilRef = 0;
    driver->SetRenderState(0x13, 0);
}

// From
// src/Rendering/0x00A1FFC0_Renderer_ScaleformRenderer_FillStyle_Disable.cpp
// FUNCTION: 0x00A1FFC0
void Renderer::ScaleformRenderer::FillStyle::Disable()
{
    mode = 0;
    texture.pTexture = 0;
}

// From
// src/Rendering/0x00A1FFD0_Renderer_ScaleformRenderer_FillStyle_SetCxform.cpp
// FUNCTION: 0x00A1FFD0
void Renderer::ScaleformRenderer::FillStyle::SetCxform(const Cxform *cx)
{
    memcpy(&cxform, cx, sizeof(Cxform));
    if (!(cxform.M_[0][1] > 1.0f) && !(cxform.M_[1][1] > 1.0f) && !(cxform.M_[2][1] > 1.0f) &&
        !(cxform.M_[3][1] > 1.0f))
    {
        hasCxformAdd = false;
        return;
    }
    hasCxformAdd = true;
}

static __forceinline void SetTexgenRow(float *row, const float *src, const float &scale)
{
    row[0] = scale * src[0];
    row[1] = src[1] * scale;
    static_cast<volatile float &>(row[3]) = scale * src[2];
}

// FUNCTION: 0x00A20020
void Renderer::ScaleformRenderer::ApplyFillTexture(const FillTexture *fill, int stage)
{
    GTextureD3D9Impl *texture = static_cast<GTextureD3D9Impl *>(fill->pTexture);
    if (!texture)
        return;

    if (texture->resource.target)
    {
        Graphics::Texture *resource = static_cast<Graphics::Texture *>(texture->resource.Get());
        texture->d3dTexture = resource->GetNativeTexture();
    }
    Graphics::TextureInternal *native;
    if (texture->d3dTexture && static_cast<Graphics::TextureInternal *>(texture->d3dTexture)->HasDeviceTexture())
    {
        native = static_cast<Graphics::TextureInternal *>(texture->d3dTexture);
    }
    else
    {
        texture->CallRecreate();
        native = static_cast<Graphics::TextureInternal *>(texture->d3dTexture);
    }
    if (!native)
        return;

    driver->SetTexture(native, stage);
    int pixelIndex = currentPixelShader;
    int atlasParameter = stage == 0 ? vertexShaders[pixelIndex].texture0 : vertexShaders[pixelIndex].texture1;
    if (atlasParameter)
    {
        float bounds[4];
        bounds[0] = texture->uvLeft;
        bounds[1] = texture->uvTop;
        bounds[2] = texture->uvRight;
        bounds[3] = texture->uvBottom;
        driver->SetShaderParameterData(vertexShaders[pixelIndex].shader, atlasParameter, bounds, sizeof(bounds));
    }

    if (fill->WrapMode == Wrap_Clamp)
    {
        driver->SetSamplerState(stage, 0, 2);
        driver->SetSamplerState(stage, 1, 2);
    }
    else
    {
        driver->SetSamplerState(stage, 0, 0);
        driver->SetSamplerState(stage, 1, 0);
    }

    const int shaderIndex = currentShader;
    Graphics::GraphicsDriver *shaderDriver = driver;
    float invWidth = 1.0f / texture->width;
    float invHeight = 1.0f / texture->height;
    float row[4];
    row[2] = 0.0f;

    SetTexgenRow(row, fill->TextureMatrix.M_[0], invWidth);
    shaderDriver->SetShaderParameterData(shaderSlotsB[shaderIndex].shader,
                                         static_cast<const volatile int &>(shaderSlotsB[shaderIndex].texgenX[stage]),
                                         row, sizeof(row));

    row[0] = invHeight * fill->TextureMatrix.M_[1][0];
    row[1] = fill->TextureMatrix.M_[1][1] * invHeight;
    row[3] = invHeight * fill->TextureMatrix.M_[1][2];
    driver->SetShaderParameterData(shaderSlotsB[currentShader].shader, shaderSlotsB[currentShader].texgenY[stage], row,
                                   sizeof(row));
}

// From src/GUI/0x00A20200_Renderer_ScaleformRenderer_ApplyCxform.cpp
// FUNCTION: 0x00A20200
void Renderer::ScaleformRenderer::ApplyCxform(const Cxform *cx)
{
    float a[4];
    float b[4];
    a[0] = cx->M_[0][0];
    a[1] = cx->M_[1][0];
    Graphics::GraphicsDriver *dev = driver;
    a[2] = cx->M_[2][0];
    a[3] = cx->M_[3][0];
    b[0] = cx->M_[0][1] / 255.0;
    b[1] = cx->M_[1][1] / 255.0;
    b[2] = cx->M_[2][1] / 255.0;
    b[3] = cx->M_[3][1] / 255.0;

    int *row = (int *)this + currentPixelShader * 7;
    dev->SetShaderParameterVector((void *)row[18], row[19], a);

    dev = driver;
    row = (int *)this + currentPixelShader * 7;
    dev->SetShaderParameterVector((void *)row[18], row[20], b);
}

static __forceinline void CopyViewport(GViewport &d, const GViewport &a)
{
    d.BufferWidth = a.BufferWidth;
    d.BufferHeight = a.BufferHeight;
    d.Left = a.Left;
    d.Top = a.Top;
    d.Width = a.Width;
    d.Height = a.Height;
    d.ScissorLeft = a.ScissorLeft;
    d.Flags = a.Flags;
    d.ScissorTop = a.ScissorTop;
    d.ScissorWidth = a.ScissorWidth;
    d.ScissorHeight = a.ScissorHeight;
    d.Scale = a.Scale;
    d.AspectRatio = a.AspectRatio;
}

static __forceinline D3DDriver::D3DViewport *DeviceViewport(int p)
{
    return reinterpret_cast<D3DDriver::D3DViewport *>(p);
}

static __forceinline void ResetStream(Renderer::GDynamicVertexStream *stream)
{
    stream->layoutIndex = 0;
    stream->Initialize();
}

inline GRenderer::~GRenderer()
{
}

// FUNCTION: 0x00A202B0
GTexture *Renderer::ScaleformRenderer::CreateTexture()
{
    GLock::Locker guard(&lock);
    ::Renderer::GTextureD3D9Impl *t = new ::Renderer::GTextureD3D9Impl(this);
    return t;
}

// From src/GUI/0x00A20340_Renderer_ScaleformRenderer_SetMatrix.cpp
// FUNCTION: 0x00A20340
void Renderer::ScaleformRenderer::SetMatrix(const Matrix &m)
{
    matrix2.M_[0][0] = m.M_[0][0];
    matrix2.M_[0][1] = m.M_[0][1];
    matrix2.M_[0][2] = m.M_[0][2];
    matrix2.M_[1][0] = m.M_[1][0];
    matrix2.M_[1][1] = m.M_[1][1];
    matrix2.M_[1][2] = m.M_[1][2];
}

// From src/GUI/0x00A20380_Renderer_ScaleformRenderer_SetUserMatrix.cpp
// FUNCTION: 0x00A20380
void Renderer::ScaleformRenderer::SetUserMatrix(const Matrix &m)
{
    for (int i = 0; i < 6; ++i)
        ((float *)&userMatrix)[i] = ((const float *)&m)[i];
}

// From src/GUI/0x00A203C0_Renderer_ScaleformRenderer_ApplyColor.cpp
// FUNCTION: 0x00A203C0
void Renderer::ScaleformRenderer::ApplyColor(GColor color)
{
    float f[5];
    f[0] = (float)(int)(color.Raw >> 24) * 0.003921568859368563;
    f[1] = (float)(int)(unsigned char)(color.Raw >> 16) * 0.003921568859368563;
    f[2] = (float)(int)(unsigned char)(color.Raw >> 8) * 0.003921568859368563;
    f[3] = (float)(int)(unsigned char)color.Raw * 0.003921568859368563;
    f[4] = f[0];
    if (blendMode == 3 || blendMode == 6)
    {
        f[1] = (f[1] - 1.0f) * f[0] + 1.0f;
        f[2] = (f[2] - 1.0f) * f[0] + 1.0f;
        f[3] = (f[3] - 1.0f) * f[0] + 1.0f;
    }
    Graphics::GraphicsDriver *dev = driver;
    int idx = currentPixelShader;
    dev->SetShaderParameterData(vertexShaders[idx].shader, vertexShaders[idx].primaryParam, &f[1], 0x10);
}

// From src/GUI/0x00A204B0_Renderer_ScaleformRenderer_FillStyleDisable.cpp
// FUNCTION: 0x00A204B0
void Renderer::ScaleformRenderer::FillStyleDisable()
{
    fillStyles[0].Disable();
}

// From src/GUI/0x00A204C0_Renderer_ScaleformRenderer_LineStyleDisable.cpp
// FUNCTION: 0x00A204C0
void Renderer::ScaleformRenderer::LineStyleDisable()
{
    fillStyles[1].Disable();
}

// From src/GUI/0x00A204D0_Renderer_ScaleformRenderer_ReleaseCachedData.cpp
// FUNCTION: 0x00A204D0
void Renderer::ScaleformRenderer::ReleaseCachedData(CachedData *data, CachedDataType type)
{
    if (data != 0)
    {
        if (type == Cached_Index)
        {
            void *h = data->GetRendererData();
            if (h != 0)
            {
                Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
                drv->DestroyStream((Graphics::RenderStream *)h);
                data->SetRendererData(0);
            }
        }
        else if (type == Cached_Vertex)
        {
            int *p = (int *)data->GetRendererData();
            if (p != 0)
            {
                if (*p != 0)
                {
                    Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
                    drv->DestroyStream((Graphics::RenderStream *)*p);
                    *p = 0;
                }
                ECMemory::Free(p);
                data->SetRendererData(0);
            }
        }
    }
}

// From src/GUI/0x00A20550_Renderer_ScaleformRenderer_RefreshTextureHandles.cpp
// FUNCTION: 0x00A20550
void Renderer::ScaleformRenderer::RefreshTextureHandles()
{
    GTextureD3D9Impl *node = textures.pNext ? static_cast<GTextureD3D9Impl *>(textures.pNext) : 0;
    for (;;)
    {
        GRendererNode *cur = node ? static_cast<GRendererNode *>(node) : 0;
        if (cur == &textures)
        {
            break;
        }
        if (node->resource.target != 0)
        {
            Graphics::Texture *tex = (Graphics::Texture *)node->resource.Get();
            node->d3dTexture = tex->GetNativeTexture();
        }
        node = node->pNext ? static_cast<GTextureD3D9Impl *>(node->pNext) : 0;
    }
}

// From src/GUI/0x00A205B0_Renderer_ScaleformRenderer_GetRenderStats.cpp
// FUNCTION: 0x00A205B0
void Renderer::ScaleformRenderer::GetRenderStats(Stats *stats, bool reset)
{
    if (stats != 0)
    {
        stats->Triangles = statTriangles;
        stats->Lines = statLines;
        stats->Primitives = statPrimitives;
        ((int *)stats)[3] = unk238;
    }
    if (reset)
    {
        statTriangles = 0;
        statLines = 0;
        statPrimitives = 0;
        unk238 = 0;
    }
}

// From
// src/Rendering/0x00A20600_Renderer_ScaleformRenderer_FillStyle_FillStyle.cpp
// FUNCTION: 0x00A20600
Renderer::ScaleformRenderer::FillStyle::FillStyle()
{
    mode = 0;
    gouraudType = GFill_Color;
    texture.pTexture = 0;
    texture2.pTexture = 0;
    hasCxformAdd = false;
}

// From
// src/Rendering/0x00A20630_Renderer_ScaleformRenderer_FillStyle_SetColor.cpp
// FUNCTION: 0x00A20630
void Renderer::ScaleformRenderer::FillStyle::SetColor(GColor c)
{
    mode = 1;
    color = c;
}
