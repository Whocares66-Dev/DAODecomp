// The original translation unit of the object 0x00A1FA00..0x00A21F10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/Format.h"
#include <limits>
#include "Renderer/ScaleformRenderer.h"
#include "Renderer/GTextureD3D9Impl.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/MaterialShaderManager.h"
#include "Graphics/MaterialVertexShader.h"
#include "Graphics/ResourceUsage.h"
#include "Graphics/DeviceState.h"
#include "Graphics/MaterialPixelShader.h"
#include "D3DDriver/D3DPixelShader.h"
#include "D3DDriver/D3DVertexShader.h"
#include "Graphics/TextureInternal.h"
#include "D3DDriver/D3DViewport.h"
#include "D3DDriver/D3DBatch.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Graphics/Texture.h"
#include "ECMemory/ECMemory.h"
#include <string.h>
#include <math.h>

bool g_scaleformVertexCacheEnabled;

template __declspec(noinline) ECBase::PoolCharString &ECBase::PoolCharString::assign(const char *,
                                                                                     ECBase::PoolCharString::size_type);

// From src/GUI/0x00A1FA00_Renderer_ScaleformRenderer_BeginFrame.cpp
// FUNCTION: 0x00A1FA00
void Renderer::ScaleformRenderer::BeginFrame()
{
    stencilRef = 0;
    maxStencilRef = 0;
    Graphics::GetCurrentDriver()->SetRenderState(Graphics::DS_DEPTHBIAS, 0);
    if (!g_scaleformVertexCacheEnabled)
    {
        stream.cachedVertexData = 0;
        stream.cachedIndexStream = 0;
    }
    stream.BeginFrame();
}

// From src/GUI/0x00A1FA50_Renderer_ScaleformRenderer_SetPixelShader.cpp
// FUNCTION: 0x00A1FA50
void Renderer::ScaleformRenderer::SetPixelShader(int index)
{
    if (index != currentPixelShader)
    {
        currentPixelShader = index;
        driver->SetPixelShader(pixelShaders[index].shader);
    }
}

// From src/GUI/0x00A1FA90_Renderer_ScaleformRenderer_SetVertexShader.cpp
// FUNCTION: 0x00A1FA90
void Renderer::ScaleformRenderer::SetVertexShader(int index)
{
    if (index != currentShader)
    {
        currentShader = index;
        driver->SetVertexShader(vertexShaders[index].shader);
    }
}

namespace Renderer
{
// FUNCTION: 0x00A1FAD0
void __cdecl MipDownsample2xA8(long *width, long *height, unsigned char *pixels)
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
    caps->BlendModes = (1 << Blend_None) | (1 << Blend_Normal) | (1 << Blend_Multiply) | (1 << Blend_Lighten) |
                       (1 << Blend_Darken) | (1 << Blend_Add) | (1 << Blend_Subtract);
    caps->VertexFormats = (1 << Vertex_None) | (1 << Vertex_XY16i) | (1 << Vertex_XY16iC32) | (1 << Vertex_XY16iCF32);
    caps->CapBits =
        Cap_Index16 | Cap_FillGouraud | Cap_FillGouraudTex | Cap_CxformAdd | Cap_NestedMasks | Cap_CanLoseData;
    caps->MaxTextureSize = 0x1000;
    return true;
}

// From src/GUI/0x00A1FBD0_Renderer_ScaleformRenderer_EndDisplay.cpp
// FUNCTION: 0x00A1FBD0
void Renderer::ScaleformRenderer::EndDisplay()
{
    if (!renderingToScreen)
    {
        driver->SetRenderState(Graphics::DS_SEPARATEALPHABLENDENABLE, 0);
        driver->SetRenderState(Graphics::DS_BLENDOPALPHA, Graphics::BLENDOP_ADD);
    }
}

// From src/GUI/0x00A1FC00_Renderer_ScaleformRenderer_SetCxform.cpp
// FUNCTION: 0x00A1FC00
void Renderer::ScaleformRenderer::SetCxform(const Cxform &cx)
{
    cxform = cx;
}

// From src/GUI/0x00A1FC20_Renderer_ScaleformRenderer_ApplyBlendMode.cpp
// FUNCTION: 0x00A1FC20
void Renderer::ScaleformRenderer::ApplyBlendMode(int mode)
{
    // blend operation, source and destination factor for each GRenderer::BlendType
    static int s_blendStates[45] = {
        Graphics::BLENDOP_ADD,         Graphics::BLEND_SRCALPHA,  Graphics::BLEND_INVSRCALPHA,  // Blend_None
        Graphics::BLENDOP_ADD,         Graphics::BLEND_SRCALPHA,  Graphics::BLEND_INVSRCALPHA,  // Blend_Normal
        Graphics::BLENDOP_ADD,         Graphics::BLEND_SRCALPHA,  Graphics::BLEND_INVSRCALPHA,  // Blend_Layer
        Graphics::BLENDOP_ADD,         Graphics::BLEND_DESTCOLOR, Graphics::BLEND_ZERO,         // Blend_Multiply
        Graphics::BLENDOP_ADD,         Graphics::BLEND_SRCALPHA,  Graphics::BLEND_INVSRCALPHA,  // Blend_Screen
        Graphics::BLENDOP_MAX,         Graphics::BLEND_SRCALPHA,  Graphics::BLEND_ONE,          // Blend_Lighten
        Graphics::BLENDOP_MIN,         Graphics::BLEND_SRCALPHA,  Graphics::BLEND_ONE,          // Blend_Darken
        Graphics::BLENDOP_ADD,         Graphics::BLEND_SRCALPHA,  Graphics::BLEND_INVSRCALPHA,  // Blend_Difference
        Graphics::BLENDOP_ADD,         Graphics::BLEND_SRCALPHA,  Graphics::BLEND_ONE,          // Blend_Add
        Graphics::BLENDOP_REVSUBTRACT, Graphics::BLEND_SRCALPHA,  Graphics::BLEND_ONE,          // Blend_Subtract
        Graphics::BLENDOP_ADD,         Graphics::BLEND_SRCALPHA,  Graphics::BLEND_INVSRCALPHA,  // Blend_Invert
        Graphics::BLENDOP_ADD,         Graphics::BLEND_DESTALPHA, Graphics::BLEND_INVDESTALPHA, // Blend_Alpha
        Graphics::BLENDOP_ADD,         Graphics::BLEND_ZERO,      Graphics::BLEND_ONE,          // Blend_Erase
        Graphics::BLENDOP_ADD,         Graphics::BLEND_SRCALPHA,  Graphics::BLEND_INVSRCALPHA,  // Blend_Overlay
        Graphics::BLENDOP_ADD,         Graphics::BLEND_SRCALPHA,  Graphics::BLEND_INVSRCALPHA,  // Blend_HardLight
    };
    if (mode >= 15u)
    {
        mode = Blend_None;
    }
    driver->SetRenderState(Graphics::DS_BLENDOP, s_blendStates[mode * 3]);
    driver->SetRenderState(Graphics::DS_SRCBLEND, s_blendStates[mode * 3 + 1]);
    driver->SetRenderState(Graphics::DS_DESTBLEND, s_blendStates[mode * 3 + 2]);
    if (!renderingToScreen)
    {
        return;
    }
    if (mode == Blend_Erase)
    {
        driver->SetRenderState(Graphics::DS_SEPARATEALPHABLENDENABLE, 1);
        driver->SetRenderState(Graphics::DS_SRCBLENDALPHA, Graphics::BLEND_DESTALPHA);
        driver->SetRenderState(Graphics::DS_DESTBLENDALPHA, Graphics::BLEND_ZERO);
        driver->SetRenderState(Graphics::DS_BLENDOPALPHA, Graphics::BLENDOP_ADD);
    }
    else if (mode == Blend_Alpha)
    {
        driver->SetRenderState(Graphics::DS_SEPARATEALPHABLENDENABLE, 1);
        driver->SetRenderState(Graphics::DS_SRCBLENDALPHA, Graphics::BLEND_ZERO);
        driver->SetRenderState(Graphics::DS_DESTBLENDALPHA, Graphics::BLEND_ONE);
        driver->SetRenderState(Graphics::DS_BLENDOPALPHA, Graphics::BLENDOP_ADD);
    }
    else
    {
        driver->SetRenderState(Graphics::DS_SEPARATEALPHABLENDENABLE, 0);
    }
}

// From src/GUI/0x00A1FD20_Renderer_ScaleformRenderer_ApplySampleMode.cpp
// FUNCTION: 0x00A1FD20
void Renderer::ScaleformRenderer::ApplySampleMode(int stage, int mode)
{
    if (sampleMode[stage] != mode)
    {
        sampleMode[stage] = mode;
        int value = Graphics::TEXFILT_POINT + (mode != Sample_Point);
        driver->SetSamplerState(stage, Graphics::SAMP_MINFILTER, value);
        driver->SetSamplerState(stage, Graphics::SAMP_MAGFILTER, value);
    }
}

// From src/GUI/0x00A1FD70_Renderer_ScaleformRenderer_BeginSubmitMask.cpp
// FUNCTION: 0x00A1FD70
void Renderer::ScaleformRenderer::BeginSubmitMask(SubmitMaskMode mode)
{
    driver->SetRenderState(Graphics::DS_COLORWRITEMASK, 0);
    driver->SetRenderState(Graphics::DS_STENCILENABLE, 1);
    driver->SetRenderState(Graphics::DS_STENCILMASK, 0xff);
    driver->SetRenderState(Graphics::DS_STENCILFAIL, Graphics::STENCILOP_KEEP);
    driver->SetRenderState(Graphics::DS_STENCILZFAIL, Graphics::STENCILOP_KEEP);
    switch (mode)
    {
    case Mask_Clear:
        driver->SetRenderState(Graphics::DS_STENCILFUNC, Graphics::CMP_ALWAYS);
        driver->SetRenderState(Graphics::DS_STENCILPASS, Graphics::STENCILOP_REPLACE);
        maxStencilRef++;
        stencilRef = maxStencilRef;
        if (maxStencilRef > 200u)
        {
            stencilRef = 1;
            maxStencilRef = 1;
            driver->SetClearStencil(0);
            driver->Clear(D3DCLEAR_STENCIL);
        }
        driver->SetRenderState(Graphics::DS_STENCILREF, stencilRef);
        break;
    case Mask_Increment:
        driver->SetRenderState(Graphics::DS_STENCILREF, stencilRef);
        driver->SetRenderState(Graphics::DS_STENCILFUNC, Graphics::CMP_EQUAL);
        driver->SetRenderState(Graphics::DS_STENCILPASS, Graphics::STENCILOP_INCR);
        stencilRef++;
        {
            unsigned current = stencilRef;
            unsigned previous = maxStencilRef;
            maxStencilRef = previous > current ? previous : current;
        }
        break;
    case Mask_Decrement:
        driver->SetRenderState(Graphics::DS_STENCILREF, stencilRef);
        driver->SetRenderState(Graphics::DS_STENCILFUNC, Graphics::CMP_EQUAL);
        driver->SetRenderState(Graphics::DS_STENCILPASS, Graphics::STENCILOP_DECR);
        stencilRef--;
        break;
    }
}

// From src/GUI/0x00A1FF10_Renderer_ScaleformRenderer_EndSubmitMask.cpp
// FUNCTION: 0x00A1FF10
void Renderer::ScaleformRenderer::EndSubmitMask()
{
    driver->SetRenderState(Graphics::DS_COLORWRITEMASK, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN |
                                                            D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA);
    driver->SetRenderState(Graphics::DS_STENCILFUNC, Graphics::CMP_EQUAL);
    driver->SetRenderState(Graphics::DS_STENCILPASS, Graphics::STENCILOP_KEEP);
    driver->SetRenderState(Graphics::DS_STENCILREF, stencilRef);
    driver->SetRenderState(Graphics::DS_STENCILMASK, 0xff);
}

// From src/GUI/0x00A1FF80_Renderer_ScaleformRenderer_DisableMask.cpp
// FUNCTION: 0x00A1FF80
void Renderer::ScaleformRenderer::DisableMask()
{
    driver->SetRenderState(Graphics::DS_COLORWRITEMASK, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN |
                                                            D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA);
    stencilRef = 0;
    driver->SetRenderState(Graphics::DS_STENCILENABLE, 0);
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
    cxform = *cx;
    if (!(cxform.M_[0][1] > 1.0f) && !(cxform.M_[1][1] > 1.0f) && !(cxform.M_[2][1] > 1.0f) &&
        !(cxform.M_[3][1] > 1.0f))
    {
        hasCxformAdd = false;
        return;
    }
    hasCxformAdd = true;
}

static inline void SetTexgenRow(float *row, const float *src, const float &scale)
{
    row[0] = scale * src[0];
    row[1] = src[1] * scale;
    row[3] = scale * src[2];
}

// FUNCTION: 0x00A20020
void Renderer::ScaleformRenderer::ApplyFillTexture(const FillTexture *fill, int stage)
{
    GTextureD3D9Impl *texture = static_cast<GTextureD3D9Impl *>(fill->pTexture);
    if (!texture)
        return;

    if (texture->resource.target)
    {
        Graphics::Texture *resource = texture->resource.Get();
        texture->d3dTexture = resource->GetNativeTexture();
    }
    Graphics::TextureInternal *native;
    if (texture->d3dTexture && texture->d3dTexture->HasDeviceTexture())
    {
        native = texture->d3dTexture;
    }
    else
    {
        texture->CallRecreate();
        native = texture->d3dTexture;
    }
    if (!native)
        return;

    driver->SetTexture(native, stage);
    int pixelIndex = currentPixelShader;
    D3DDriver::ShaderParameter *atlasParameter =
        stage == 0 ? pixelShaders[pixelIndex].texture0 : pixelShaders[pixelIndex].texture1;
    if (atlasParameter)
    {
        float bounds[4];
        bounds[0] = texture->uvLeft;
        bounds[1] = texture->uvTop;
        bounds[2] = texture->uvRight;
        bounds[3] = texture->uvBottom;
        driver->SetShaderParameterData(pixelShaders[pixelIndex].shader, atlasParameter, bounds, sizeof(bounds));
    }

    if (fill->WrapMode == Wrap_Clamp)
    {
        driver->SetSamplerState(stage, Graphics::SAMP_ADDRESSU, Graphics::TEXADD_CLAMP);
        driver->SetSamplerState(stage, Graphics::SAMP_ADDRESSV, Graphics::TEXADD_CLAMP);
    }
    else
    {
        driver->SetSamplerState(stage, Graphics::SAMP_ADDRESSU, Graphics::TEXADD_WRAP);
        driver->SetSamplerState(stage, Graphics::SAMP_ADDRESSV, Graphics::TEXADD_WRAP);
    }

    const float invWidth = 1.0f / texture->width;
    const float invHeight = 1.0f / texture->height;
    const GMatrix2D &matrix = fill->TextureMatrix;
    float row[4];
    row[2] = 0.0f;

    SetTexgenRow(row, matrix.M_[0], invWidth);
    driver->SetShaderParameterData(vertexShaders[currentShader].shader, vertexShaders[currentShader].texgenX[stage],
                                   row, sizeof(row));

    SetTexgenRow(row, matrix.M_[1], invHeight);
    driver->SetShaderParameterData(vertexShaders[currentShader].shader, vertexShaders[currentShader].texgenY[stage],
                                   row, sizeof(row));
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

    dev->SetShaderParameterVector(pixelShaders[currentPixelShader].shader,
                                  pixelShaders[currentPixelShader].primaryParam, a);

    dev = driver;
    dev->SetShaderParameterVector(pixelShaders[currentPixelShader].shader,
                                  pixelShaders[currentPixelShader].colorAddParam, b);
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
    matrix2 = m;
}

// From src/GUI/0x00A20380_Renderer_ScaleformRenderer_SetUserMatrix.cpp
// FUNCTION: 0x00A20380
void Renderer::ScaleformRenderer::SetUserMatrix(const Matrix &m)
{
    userMatrix = m;
}

// From src/GUI/0x00A203C0_Renderer_ScaleformRenderer_ApplyColor.cpp
// FUNCTION: 0x00A203C0
void Renderer::ScaleformRenderer::ApplyColor(GColor color)
{
    const float channelScale = 1.0f / 255.0f;
    float rgba[4];
    const float alpha = color.Channels.Alpha * channelScale;
    rgba[0] = color.Channels.Red * channelScale;
    rgba[1] = color.Channels.Green * channelScale;
    rgba[2] = color.Channels.Blue * channelScale;
    rgba[3] = alpha;
    if (blendMode == Blend_Multiply || blendMode == Blend_Darken)
    {
        rgba[0] = (rgba[0] - 1.0f) * alpha + 1.0f;
        rgba[1] = (rgba[1] - 1.0f) * alpha + 1.0f;
        rgba[2] = (rgba[2] - 1.0f) * alpha + 1.0f;
    }
    Graphics::GraphicsDriver *dev = driver;
    int idx = currentPixelShader;
    dev->SetShaderParameterData(pixelShaders[idx].shader, pixelShaders[idx].primaryParam, rgba, sizeof(rgba));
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
            Graphics::IndexRenderStream *indices = static_cast<Graphics::IndexRenderStream *>(data->GetRendererData());
            if (indices != 0)
            {
                Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
                drv->DestroyStream(indices);
                data->SetRendererData(0);
            }
        }
        else if (type == Cached_Vertex)
        {
            D3DDriver::VertexStreamBinding *binding =
                static_cast<D3DDriver::VertexStreamBinding *>(data->GetRendererData());
            if (binding != 0)
            {
                if (binding->stream != 0)
                {
                    Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
                    drv->DestroyStream(binding->stream);
                    binding->stream = 0;
                }
                delete binding;
                data->SetRendererData(0);
            }
        }
    }
}

// From src/GUI/0x00A20550_Renderer_ScaleformRenderer_RefreshTextureHandles.cpp
// FUNCTION: 0x00A20550
void Renderer::ScaleformRenderer::RefreshTextureHandles()
{
    GTextureD3D9Impl *node = static_cast<GTextureD3D9Impl *>(textures.pNext);
    while (node != &textures)
    {
        if (node->resource.target != 0)
        {
            Graphics::Texture *tex = node->resource.Get();
            node->d3dTexture = tex->GetNativeTexture();
        }
        node = static_cast<GTextureD3D9Impl *>(node->pNext);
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
        stats->Masks = statMasks;
    }
    if (reset)
    {
        statTriangles = 0;
        statLines = 0;
        statPrimitives = 0;
        statMasks = 0;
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

// FUNCTION: 0x00A20640
inline GRenderer::~GRenderer()
{
}

// FUNCTION: 0x00A20650 GRenderer::`scalar deleting destructor'

// From src/GUI/0x00A20680_Renderer_ScaleformRenderer_ApplyMatrix.cpp
// FUNCTION: 0x00A20680
void Renderer::ScaleformRenderer::ApplyMatrix(const GMatrix2D *mat)
{
    GMatrix2D t(matrix);
    t.Prepend(*mat);

    float m[16];
    m[0] = t.M_[0][0];
    int idx = currentShader;
    m[1] = t.M_[0][1];
    m[2] = 0.0f;
    m[3] = t.M_[0][2];
    m[4] = t.M_[1][0];
    m[5] = t.M_[1][1];
    m[6] = 0.0f;
    m[7] = t.M_[1][2];
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 1.0f;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;

    Graphics::GraphicsDriver *dev = driver;
    dev->SetShaderParameterData(vertexShaders[currentShader].shader, vertexShaders[currentShader].primaryParam, m,
                                0x40);
}

// From src/GUI/0x00A20770_Renderer_ScaleformRenderer_FillStyleColor.cpp
// FUNCTION: 0x00A20770
void Renderer::ScaleformRenderer::FillStyleColor(GColor color)
{
    fillStyles[0].SetColor(cxform.Transform(color));
}

// From src/GUI/0x00A207A0_Renderer_ScaleformRenderer_LineStyleColor.cpp
// FUNCTION: 0x00A207A0
void Renderer::ScaleformRenderer::LineStyleColor(GColor color)
{
    fillStyles[1].SetColor(cxform.Transform(color));
}

// From src/GUI/0x00A207D0_Renderer_ScaleformRenderer_SetVertexData.cpp
// FUNCTION: 0x00A207D0
void Renderer::ScaleformRenderer::SetVertexData(const void *vertices, int count, VertexFormat format,
                                                CacheProvider *cache)
{
    stream.cachedVertexData = 0;
    if (g_scaleformVertexCacheEnabled && cache && format)
    {
        const int size = format == Vertex_XY16iC32
                             ? sizeof(VertexXY16iC32)
                             : (format == Vertex_XY16iCF32 ? sizeof(VertexXY16iCF32) : sizeof(VertexXY16i));
        if (!cache->GetCachedData(this))
        {
            CachedData *cd = cache->CreateCachedData(Cached_Vertex, this);
            if (cd)
            {
                Graphics::VertexRenderStream *r =
                    driver->CreateVertexStream(vertices, size * count, Graphics::UsageWriteOnly, 1, false, false);
                if (r)
                {
                    D3DDriver::VertexStreamBinding *h = new D3DDriver::VertexStreamBinding;
                    h->offset = 0;
                    h->stream = static_cast<D3DDriver::D3DVertexStreamDriver *>(r);
                    h->number = 0;
                    cd->SetRendererData(h);
                }
            }
        }
        CachedData *q = cache->GetCachedData(this);
        if (q && q->GetRendererData())
        {
            stream.cachedVertexData = static_cast<D3DDriver::VertexStreamBinding *>(q->GetRendererData());
        }
    }
    stream.SetVertexData(vertices, count, format);
}

// From src/GUI/0x00A208E0_Renderer_ScaleformRenderer_SetIndexData.cpp
// FUNCTION: 0x00A208E0
void Renderer::ScaleformRenderer::SetIndexData(const void *indices, int count, IndexFormat format, CacheProvider *cache)
{
    if (format != Index_16)
        return;
    stream.cachedIndexStream = 0;
    if (g_scaleformVertexCacheEnabled && cache)
    {
        if (!cache->GetCachedData(this))
        {
            CachedData *cd = cache->CreateCachedData(Cached_Index, this);
            if (cd)
                cd->SetRendererData(driver->CreateIndexStream(indices, count * sizeof(*stream.sourceIndices),
                                                              Graphics::UsageWriteOnly, Graphics::IndexFormat16));
        }
        CachedData *q = cache->GetCachedData(this);
        if (q && q->GetRendererData())
            stream.cachedIndexStream = static_cast<Graphics::IndexRenderStream *>(q->GetRendererData());
    }
    stream.SetIndexData(indices, count);
}

// From src/GUI/0x00A209A0_Renderer_ScaleformRenderer_DrawBitmaps.cpp
// FUNCTION: 0x00A209A0
void Renderer::ScaleformRenderer::DrawBitmaps(BitmapDesc *bitmaps, int listSize, int startIndex, int count,
                                              const GTexture *texture, const Matrix &m, CacheProvider *cache)
{
    const GTextureD3D9Impl *tex = static_cast<const GTextureD3D9Impl *>(texture);
    if (bitmaps != 0 && tex != 0 &&
        ((tex->d3dTexture != 0 && tex->d3dTexture->HasDeviceTexture()) || tex->CallRecreate()))
    {
        ApplyBlendMode(blendMode);
        ApplySampleMode(0, Sample_Linear);
        driver->SetRenderState(Graphics::DS_ALPHABLENDENABLE, 1);

        const int format = tex->GetFormat();
        const bool useTextShader =
            format == Graphics::FormatA8 || format == Graphics::FormatA8L8 || format == Graphics::FormatA4R4G4B4;
        if (useTextShader)
            SetPixelShader(4);
        else if (blendMode == Blend_Multiply || blendMode == Blend_Darken)
            SetPixelShader(6);
        else
            SetPixelShader(5);

        ApplyCxform(&cxform);
        driver->SetTexture(tex->d3dTexture, 0);
        const int pixelIndex = currentPixelShader;
        D3DDriver::ShaderParameter *atlasParameter = pixelShaders[pixelIndex].texture0;
        if (atlasParameter)
        {
            float bounds[4];
            bounds[0] = tex->uvLeft;
            bounds[1] = tex->uvTop;
            bounds[2] = tex->uvRight;
            bounds[3] = tex->uvBottom;
            driver->SetShaderParameterData(pixelShaders[pixelIndex].shader, atlasParameter, bounds, sizeof(bounds));
        }
        driver->SetSamplerState(0, Graphics::SAMP_ADDRESSU, Graphics::TEXADD_CLAMP);
        driver->SetSamplerState(0, Graphics::SAMP_ADDRESSV, Graphics::TEXADD_CLAMP);
        stream.layoutIndex = 1;
        SetVertexShader(1);
        ApplyMatrix(&m);
        stream.DrawBitmaps(bitmaps, startIndex, count);
        statTriangles += count * 2;
    }
}

// From src/Rendering/0x00A20B30_Renderer_ScaleformRenderer_FillStyle_Apply.cpp
// FUNCTION: 0x00A20B30
void Renderer::ScaleformRenderer::FillStyle::Apply(ScaleformRenderer *r)
{
    r->ApplyBlendMode(r->blendMode);
    int alphaBlend = color.Channels.Alpha == 0xff && r->blendMode <= Blend_Normal && mode != 3 ? 0 : 1;
    r->driver->SetRenderState(Graphics::DS_ALPHABLENDENABLE, alphaBlend);

    if (mode == 1)
    {
        r->SetPixelShader(1);
        r->ApplyColor(color);
        return;
    }
    if (mode == 2)
    {
        r->ApplyColor(color);
        r->ApplySampleMode(0, texture.SampleMode);
        if (texture.pTexture == 0)
        {
            r->SetPixelShader(0);
            return;
        }
        r->driver->SetRenderState(Graphics::DS_ALPHABLENDENABLE, 1);
        if (r->blendMode == Blend_Multiply || r->blendMode == Blend_Darken)
        {
            r->SetPixelShader(3);
        }
        else
        {
            r->SetPixelShader(2);
        }
        r->ApplyCxform(&cxform);
        r->ApplyFillTexture(&texture, 0);
    }
}

// From
// src/Rendering/0x00A20C20_Renderer_ScaleformRenderer_FillStyle_SetBitmap.cpp
// FUNCTION: 0x00A20C20
void Renderer::ScaleformRenderer::FillStyle::SetBitmap(const FillTexture *fill, const Cxform *cx)
{
    mode = 2;
    texture = *fill;
    color.Raw = 0xFFFFFFFF;
    SetCxform(cx);
}

// From
// src/Rendering/0x00A20C80_Renderer_ScaleformRenderer_FillStyle_SetGouraud.cpp
// FUNCTION: 0x00A20C80
void Renderer::ScaleformRenderer::FillStyle::SetGouraud(GouraudFillType type, const FillTexture *tex0,
                                                        const FillTexture *tex1, const FillTexture *tex2,
                                                        const Cxform *cx)
{
    if (!tex0 && !tex1 && !tex2)
    {
        SetCxform(cx);
        texture.pTexture = 0;
    }
    else
    {
        const FillTexture *t = tex0;
        if (!t)
            t = tex1;
        SetBitmap(t, cx);
        if (tex1)
            texture2 = *tex1;
    }
    gouraudType = type;
    mode = 3;
}

// From src/GUI/0x00A20D20_Renderer_ScaleformRenderer_FillStyleBitmap.cpp
// FUNCTION: 0x00A20D20
void Renderer::ScaleformRenderer::FillStyleBitmap(const FillTexture *fill)
{
    fillStyles[0].SetBitmap(fill, &cxform);
}

// From src/GUI/0x00A20D40_Renderer_ScaleformRenderer_FillStyleGouraud.cpp
// FUNCTION: 0x00A20D40
void Renderer::ScaleformRenderer::FillStyleGouraud(GouraudFillType type, const FillTexture *tex0,
                                                   const FillTexture *tex1, const FillTexture *tex2)
{
    fillStyles[0].SetGouraud(type, tex0, tex1, tex2, &cxform);
}

// From src/GUI/0x00A20D70_Renderer_ScaleformRenderer_DrawIndexedTriList.cpp
// FUNCTION: 0x00A20D70
void Renderer::ScaleformRenderer::DrawIndexedTriList(int baseVertexIndex, int minVertexIndex, int numVertices,
                                                     int startIndex, int triangleCount)
{
    if (stream.sourceVertices != 0 && stream.sourceIndices != 0)
    {
        const VertexFormat format = stream.vertexFormat;
        if (fillStyles[0].mode == 3)
        {
            if (format == Vertex_XY16iC32)
            {
                stream.layoutIndex = 2;
                SetVertexShader(2);
            }
            else if (format == Vertex_XY16iCF32)
            {
                stream.layoutIndex = 3;
                if (fillStyles[0].gouraudType != GFill_2Texture)
                {
                    SetVertexShader(3);
                }
                else
                {
                    SetVertexShader(4);
                }
            }
        }
        else
        {
            SetVertexShader(0);
            stream.layoutIndex = 0;
        }
        fillStyles[0].Apply(this);
        ApplyMatrix(&matrix2);
        int params[5];
        params[0] = baseVertexIndex;
        params[1] = minVertexIndex;
        params[2] = numVertices;
        params[3] = startIndex;
        params[4] = triangleCount;
        if (stream.PrepareIndexedPrimitive(params))
        {
            stream.DrawIndexedPrimitive();
            statTriangles += triangleCount;
            statPrimitives += 1;
            stream.cachedVertexData = 0;
            stream.cachedIndexStream = 0;
        }
    }
}

// From src/GUI/0x00A20E80_Renderer_ScaleformRenderer_DrawLineStrip.cpp
// FUNCTION: 0x00A20E80
void Renderer::ScaleformRenderer::DrawLineStrip(int baseVertexIndex, int lineCount)
{
    if (stream.sourceVertices != 0)
    {
        stream.layoutIndex = 0;
        SetVertexShader(0);
        fillStyles[1].Apply(this);
        ApplyMatrix(&matrix2);
        if (stream.UploadVertexRange(baseVertexIndex, lineCount + 1))
        {
            stream.DrawLineStrip(lineCount);
            statLines += lineCount;
            statPrimitives += 1;
            stream.cachedVertexData = 0;
            stream.cachedIndexStream = 0;
        }
    }
}

static inline void SetViewport(Graphics::IViewport *viewport, int left, int top, int width, int height)
{
    viewport->Set(left, top, width, height, 0, 0);
}

// FUNCTION: 0x00A20F10
void Renderer::ScaleformRenderer::BeginDisplay(GColor backgroundColor, const GViewport &viewport, float x0, float x1,
                                               float y0, float y1)
{
    driver = Graphics::GetCurrentDriver();
    if (!renderingToScreen)
    {
        driver->SetRenderState(Graphics::DS_SEPARATEALPHABLENDENABLE, 1);
        driver->SetRenderState(Graphics::DS_SRCBLENDALPHA, Graphics::BLEND_ONE);
        driver->SetRenderState(Graphics::DS_DESTBLENDALPHA, Graphics::BLEND_ONE);
        driver->SetRenderState(Graphics::DS_BLENDOPALPHA, Graphics::BLENDOP_MAX);
    }

    frameRectWidth = fabs(x1 - x0);
    frameRectHeight = fabs(y1 - y0);
    DisplaySettings display = driver->GetDisplaySettings();
    float w = x1 - x0, h = y1 - y0;
    if (w < 1.0f)
        w = 1.0f;
    if (h < 1.0f)
        h = 1.0f;

    float bx0 = x0, bx1 = x1, by0 = y0, by1 = y1;
    GViewport v(viewport);
    int left = v.Left, top = v.Top, width = v.Width, height = v.Height;
    if (left < 0)
    {
        float clipped = -left;
        bx0 = clipped * w / width + bx0;
        if (-left >= width)
            v.Width = 0;
        else
            v.Width += left;
        v.Left = 0;
    }
    if (left + width > display.width)
    {
        unsigned visibleWidth = display.width - left;
        bx1 = visibleWidth * w / width + x0;
        v.Width = display.width - v.Left;
    }
    if (top < 0)
    {
        float clipped = -top;
        by0 = clipped * h / height + by0;
        if (-top >= height)
            v.Height = 0;
        else
            v.Height += top;
        v.Top = 0;
    }
    if (top + height > display.height)
    {
        unsigned visibleHeight = display.height - top;
        by1 = visibleHeight * h / height + y0;
        v.Height = display.height - v.Top;
    }
    w = bx1 - bx0;
    h = by1 - by0;

    if (v.Flags & GViewport::View_UseScissorRect)
    {
        int oldx = v.ScissorLeft, oldy = v.ScissorTop;
        if (v.ScissorLeft < v.Left)
            v.ScissorLeft = v.Left;
        if (v.ScissorTop < v.Top)
            v.ScissorTop = v.Top;
        v.ScissorWidth += oldx - v.ScissorLeft;
        v.ScissorHeight += oldy - v.ScissorTop;
        if (v.ScissorLeft + v.ScissorWidth > v.Left + v.Width)
            v.ScissorWidth = (v.Width - v.ScissorLeft) + v.Left;
        if (v.ScissorTop + v.ScissorHeight > v.Top + v.Height)
            v.ScissorHeight = (v.Height - v.ScissorTop) + v.Top;
        if (!useFixedViewport)
            SetViewport(deviceViewport, v.ScissorLeft, v.ScissorTop, v.ScissorWidth, v.ScissorHeight);

        double xscale = w / v.Width;
        bx0 = (v.ScissorLeft - v.Left) * xscale + bx0;
        double yscale = h / v.Height;
        by0 = (v.ScissorTop - v.Top) * yscale + by0;
        w = v.ScissorWidth * xscale;
        h = v.ScissorHeight * yscale;
    }
    else if (!useFixedViewport)
    {
        SetViewport(deviceViewport, v.Left, v.Top, v.Width, v.Height);
    }
    if (useFixedViewport)
        SetViewport(deviceViewport, fixedViewportLeft, fixedViewportTop, this->width, this->height);
    driver->ApplyViewport(deviceViewport);

    matrix.SetIdentity();
    matrix.M_[0][0] = 2.0 / w;
    matrix.M_[1][1] = -2.0 / h;
    float halfPixelX = deviceViewport->GetWidth() > 0 ? 1.0f / deviceViewport->GetWidth() : 0.0f;
    float halfPixelY = deviceViewport->GetHeight() > 0 ? 1.0f / deviceViewport->GetHeight() : 0.0f;
    matrix.M_[0][2] = -1.0 - bx0 * matrix.M_[0][0] - halfPixelX;
    matrix.M_[1][2] = 1.0f - matrix.M_[1][1] * by0 + halfPixelY;
    matrix.Prepend(userMatrix);

    blendStack.clear();
    blendStack.reserve(16);

    blendMode = Blend_None;
    driver->SetRenderState(Graphics::DS_ALPHABLENDENABLE, 1);
    ApplyBlendMode(blendMode);
    driver->SetRenderState(Graphics::DS_ALPHATESTENABLE, 0);
    float bias = -0.5f;
    int biasBits;
    memcpy(&biasBits, &bias, sizeof(biasBits));
    sampleMode[0] = Sample_Linear;
    sampleMode[1] = Sample_Linear;
    driver->SetSamplerState(0, Graphics::SAMP_MINFILTER, Graphics::TEXFILT_LINEAR);
    driver->SetSamplerState(0, Graphics::SAMP_MAGFILTER, Graphics::TEXFILT_LINEAR);
    driver->SetSamplerState(0, Graphics::SAMP_MIPFILTER, Graphics::TEXFILT_LINEAR);
    driver->SetSamplerState(1, Graphics::SAMP_MINFILTER, Graphics::TEXFILT_LINEAR);
    driver->SetSamplerState(1, Graphics::SAMP_MAGFILTER, Graphics::TEXFILT_LINEAR);
    driver->SetSamplerState(1, Graphics::SAMP_MIPFILTER, Graphics::TEXFILT_LINEAR);
    driver->SetSamplerState(0, Graphics::SAMP_MIPMAPLODBIAS, biasBits);
    driver->SetRenderState(Graphics::DS_ZWRITEENABLE, 0);
    driver->SetRenderState(Graphics::DS_ZENABLE, Graphics::ZBUFFERENABLE_FALSE);
    driver->SetRenderState(Graphics::DS_CLIPPLANEENABLE, 0);
    driver->SetRenderState(Graphics::DS_SCISSORTESTENABLE, 0);
    driver->SetRenderState(Graphics::DS_COLORWRITEMASK, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN |
                                                            D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA);
    driver->SetRenderState(Graphics::DS_STENCILENABLE, 0);
    driver->SetRenderState(Graphics::DS_CULLMODE, Graphics::CULL_NONE);
    driver->SetRenderState(Graphics::DS_ZFUNC, Graphics::CMP_ALWAYS);

    currentShader = -1;
    currentPixelShader = 0;
    SetVertexShader(0);
    SetPixelShader(1);
}

// FUNCTION: 0x00A215E0
void Renderer::ScaleformRenderer::PushBlendMode(BlendType mode)
{
    blendStack.push_back(blendMode);
    if (mode > Blend_Layer && blendMode != mode)
    {
        blendMode = mode;
        ApplyBlendMode(mode);
    }
}

// FUNCTION: 0x00A21630
void Renderer::ScaleformRenderer::PopBlendMode()
{
    if (blendStack.size() != 0)
    {
        int mode = Blend_None;
        int i = blendStack.size() - 1;
        if (i >= 0)
        {
            do
            {
                if (blendStack[i] > Blend_Layer)
                {
                    mode = blendStack[i];
                    break;
                }
                --i;
            } while (i >= 0);
        }
        blendStack.pop_back();
        if (mode != blendMode)
        {
            blendMode = mode;
            ApplyBlendMode(mode);
        }
    }
}

// FUNCTION: 0x00A216B0 Renderer::ScaleformRenderer::PixelShaderRecord::~PixelShaderRecord

// FUNCTION: 0x00A216C0
Renderer::ScaleformRenderer::~ScaleformRenderer()
{
    GLock::Locker guard(&lock);
    while (textures.pNext != &textures)
        static_cast<GTextureD3D9Impl *>(textures.pNext)->RemoveFromRenderer();
}

// FUNCTION: 0x00A217D0 Renderer::ScaleformRenderer::`scalar deleting destructor'

// FUNCTION: 0x00A217F0 Renderer::ScaleformRenderer::PixelShaderRecord::PixelShaderRecord

// FUNCTION: 0x00A21800
void Renderer::ScaleformRenderer::ReleaseShaders()
{
    VertexShaderRecord *vertex = vertexShaders;
    int n = 5;
    do
    {
        vertex->handle = 0;
        ++vertex;
        n = n - 1;
    } while (n != 0);

    PixelShaderRecord *pixel = pixelShaders;
    n = 7;
    do
    {
        pixel->handle = 0;
        ++pixel;
        n = n - 1;
    } while (n != 0);
}

// FUNCTION: 0x00A21850
void Renderer::ScaleformRenderer::OnDeviceLost()
{
    ReleaseShaders();
}

// From src/GUI/0x00A21860_Renderer_ScaleformRenderer_LoadShaders.cpp
// FUNCTION: 0x00A21860
bool Renderer::ScaleformRenderer::LoadShaders()
{
    static const wchar_t *s_vertexShaderNames[5] = {L"scaleform_strip.vsh", L"scaleform_glyph.vsh",
                                                    L"scaleform_XY16iC32.vsh", L"scaleform_XY16iCF32.vsh",
                                                    L"scaleform_XY16iCF32_T2.vsh"};
    static const wchar_t *s_pixelShaderNames[6] = {L"scaleform_solid.psh",     L"scaleform_cxform.psh",
                                                   L"scaleform_cxformmul.psh", L"scaleform_text.psh",
                                                   L"scaleform_textcolor.psh", L"scaleform_textcolormult.psh"};

    bool loaded = true;
    ECBase::ECString name;
    Graphics::MaterialShaderManager *manager = Graphics::MaterialShaderManager::Get();
    for (int i = 0; i < 5; ++i)
    {
        name.Assign(s_vertexShaderNames[i]);
        vertexShaders[i].handle = manager->GetVertexShader(name);
        if (vertexShaders[i].handle.target == 0)
        {
            loaded = false;
            break;
        }
        Graphics::MaterialVertexShader *vs = vertexShaders[i].handle.Get();
        vertexShaders[i].shader = vs->GetDeviceShader();
        vertexShaders[i].texgenX[0] =
            driver->vfunction70(vertexShaders[i].shader, ECBase::PoolCharString("texgenx0", 8));
        vertexShaders[i].texgenY[0] =
            driver->vfunction70(vertexShaders[i].shader, ECBase::PoolCharString("texgeny0", 8));
        vertexShaders[i].texgenX[1] =
            driver->vfunction70(vertexShaders[i].shader, ECBase::PoolCharString("texgenx1", 8));
        vertexShaders[i].texgenY[1] =
            driver->vfunction70(vertexShaders[i].shader, ECBase::PoolCharString("texgeny1", 8));
        vertexShaders[i].primaryParam = driver->vfunction70(vertexShaders[i].shader, ECBase::PoolCharString("mvp", 3));
    }

    for (int i = 0; i < 6; ++i)
    {
        name.Assign(s_pixelShaderNames[i]);
        pixelShaders[i + 1].handle = manager->GetPixelShader(name);
        if (pixelShaders[i + 1].handle.target == 0)
        {
            loaded = false;
            break;
        }
        Graphics::MaterialPixelShader *ps = pixelShaders[i + 1].handle.Get();
        pixelShaders[i + 1].shader = ps->GetDeviceShader();
        pixelShaders[i + 1].primaryParam =
            driver->vfunction70(pixelShaders[i + 1].shader, ECBase::PoolCharString("cmul", 4));
        pixelShaders[i + 1].colorAddParam =
            driver->vfunction70(pixelShaders[i + 1].shader, ECBase::PoolCharString("cadd", 4));
        pixelShaders[i + 1].texture0 =
            driver->vfunction70(pixelShaders[i + 1].shader, ECBase::PoolCharString("cAtlasOffsetScale0", 0x12));
        pixelShaders[i + 1].texture1 =
            driver->vfunction70(pixelShaders[i + 1].shader, ECBase::PoolCharString("cAtlasOffsetScale1", 0x12));
    }

    if (!loaded)
    {
        ReleaseShaders();
        return false;
    }
    return true;
}

static inline void ResetStream(Renderer::GDynamicVertexStream *stream)
{
    stream->layoutIndex = 0;
    stream->Initialize();
}

// FUNCTION: 0x00A21D20
Renderer::ScaleformRenderer::ScaleformRenderer() : statTriangles(0), statLines(0), statPrimitives(0), statMasks(0)
{
    GRendererNode *head = &textures;
    head->pPrev = head;
    head->pNext = head;
    useFixedViewport = 0;
    width = 0x400;
    height = 0x300;
    fixedViewportLeft = 0;
    fixedViewportTop = 0;
    Graphics::GraphicsDriver *currentDriver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    driver = currentDriver;
    deviceViewport = currentDriver->CreateViewport();
    unk1B0 = 0;
    unk1B1 = 0;
    unk1B3 = 0;
    unk1B2 = 0;
    stencilRef = 0;
    maxStencilRef = 0;
    currentShader = -1;
    currentPixelShader = 0;
    unk3C = 0;
    sampleMode[0] = 0;
    sampleMode[1] = 0;
    blendStack.set_size_policy(GTL::garray<int>::Buffer_NoShrink);
    LoadShaders();
    ResetStream(&stream);
    renderingToScreen = true;
}

// FUNCTION: 0x00A21F00
bool Renderer::ScaleformRenderer::OnDeviceReset()
{
    return LoadShaders();
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Renderer::ScaleformRenderer::ReleaseResources()
{
}

float DAT_00c4bdfc = std::numeric_limits<float>::infinity();
double DAT_00c4be00 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00AD4730 `dynamic initializer for 'DAT_00c4bdfc''
// FUNCTION: 0x00AD4740 `dynamic initializer for 'DAT_00c4be00''
