// The original translation unit of the object 0x00A1FA00..0x00A21F10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include <limits>
#include "Renderer/ScaleformRenderer.h"
#include "Renderer/GTextureD3D9Impl.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/MaterialShaderManager.h"
#include "Graphics/MaterialVertexShader.h"
#include "Graphics/MaterialPixelShader.h"
#include "D3DDriver/D3DPixelShader.h"
#include "D3DDriver/D3DVertexShader.h"
#include "Graphics/TextureInternal.h"
#include "D3DDriver/D3DViewport.h"
#include "D3DDriver/D3DBatch.h"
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

static inline void SetTexgenRow(float *row, const float *src, const float &scale)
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
    D3DDriver::ShaderParameter *atlasParameter = stage == 0 ? vertexShaders[pixelIndex].texture0 : vertexShaders[pixelIndex].texture1;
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
                                         static_cast<D3DDriver::ShaderParameter *const volatile &>(
                                             shaderSlotsB[shaderIndex].texgenX[stage]),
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

    dev->SetShaderParameterVector(vertexShaders[currentPixelShader].shader,
                                  vertexShaders[currentPixelShader].primaryParam, a);

    dev = driver;
    dev->SetShaderParameterVector(vertexShaders[currentPixelShader].shader,
                                  vertexShaders[currentPixelShader].colorAddParam, b);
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

// FUNCTION: 0x00A20640
inline GRenderer::~GRenderer()
{
}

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
    dev->SetShaderParameterData(shaderSlotsB[currentShader].shader, shaderSlotsB[currentShader].primaryParam, m, 0x40);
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
        int size = format == Vertex_XY16iC32 ? 8 : (format == Vertex_XY16iCF32 ? 12 : 4);
        if (!cache->GetCachedData(this))
        {
            CachedData *cd = cache->CreateCachedData(Cached_Vertex, this);
            if (cd)
            {
                Graphics::VertexRenderStream *r =
                    driver->CreateVertexStream((void *)vertices, size * count, 2, 1, 0, 0);
                if (r)
                {
                    D3DDriver::VertexStreamBinding *h =
                        static_cast<D3DDriver::VertexStreamBinding *>(::operator new(0x10));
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
    stream.SetVertexData((void *)vertices, count, format);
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
                cd->SetRendererData(driver->CreateIndexStream(indices, count * 2, 2, 0));
        }
        CachedData *q = cache->GetCachedData(this);
        if (q && q->GetRendererData())
            stream.cachedIndexStream = (Graphics::IndexRenderStream *)q->GetRendererData();
    }
    stream.SetIndexData((void *)indices, count);
}

// From src/GUI/0x00A209A0_Renderer_ScaleformRenderer_DrawBitmaps.cpp
// FUNCTION: 0x00A209A0
void Renderer::ScaleformRenderer::DrawBitmaps(BitmapDesc *bitmaps, int listSize, int startIndex, int count,
                                              const GTexture *texture, const Matrix &m, CacheProvider *cache)
{
    GTextureD3D9Impl *tex = (GTextureD3D9Impl *)texture;
    if (bitmaps != 0 && tex != 0 &&
        ((tex->d3dTexture != 0 && ((Graphics::TextureInternal *)tex->d3dTexture)->HasDeviceTexture()) ||
         tex->CallRecreate()))
    {
        ApplyBlendMode(blendMode);
        ApplySampleMode(0, 1);
        driver->SetRenderState(0xb, 1);
        int fmt = tex->GetFormat();
        if (fmt == 5)
            goto four;
        if (fmt == 14)
            goto four;
        if (fmt == 37)
            goto four;
        if (blendMode == 3 || blendMode == 6)
            goto six;
        SetPixelShader(5);
        goto end;
    six:
        SetPixelShader(6);
        goto end;
    four:
        SetPixelShader(4);
    end:;
        ApplyCxform(&cxform);
        driver->SetTexture(tex->d3dTexture, 0);
        int idx = currentPixelShader;
        D3DDriver::ShaderParameter *v = vertexShaders[idx].texture0;
        if (v != 0)
        {
            float r[4];
            r[0] = tex->uvLeft;
            r[1] = tex->uvTop;
            r[2] = tex->uvRight;
            r[3] = tex->uvBottom;
            driver->SetShaderParameterData(vertexShaders[idx].shader, v, r, 0x10);
        }
        driver->SetSamplerState(0, 0, 2);
        driver->SetSamplerState(0, 1, 2);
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
    int uVar1;
    if (color.Channels.Alpha == 0xff && r->blendMode <= 1 && mode != 3)
    {
        uVar1 = 0;
    }
    else
    {
        uVar1 = 1;
    }
    r->driver->SetRenderState(0xb, uVar1);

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
        const FillTexture *fill = &texture;
        if (texture.pTexture == 0)
        {
            r->SetPixelShader(0);
            return;
        }
        r->driver->SetRenderState(0xb, 1);
        if (r->blendMode == 3 || r->blendMode == 6)
        {
            r->SetPixelShader(3);
        }
        else
        {
            r->SetPixelShader(2);
        }
        r->ApplyCxform(&cxform);
        r->ApplyFillTexture(fill, 0);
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
        int mode = stream.vertexFormat;
        if (fillStyles[0].mode == 3)
        {
            if (mode == 3)
            {
                stream.layoutIndex = 2;
                SetVertexShader(2);
            }
            else if (mode == 4)
            {
                stream.layoutIndex = 3;
                if (fillStyles[0].gouraudType != 3)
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

static inline D3DDriver::D3DViewport *DeviceViewport(int p)
{
    return reinterpret_cast<D3DDriver::D3DViewport *>(p);
}

static inline void CopyViewport(GViewport &d, const GViewport &a)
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

// FUNCTION: 0x00A20F10
void Renderer::ScaleformRenderer::BeginDisplay(GColor backgroundColor, const GViewport &viewport, float x0, float x1,
                                               float y0, float y1)
{
    driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
    if (!renderingToScreen)
    {
        driver->SetRenderState(0x2f, 1);
        driver->SetRenderState(0x30, 9);
        driver->SetRenderState(0x31, 9);
        driver->SetRenderState(0x32, 0x32);
    }

    float dx = x1 - x0;
    frameRectWidth = (float)fabs(dx);
    float dy = y1 - y0;
    frameRectHeight = (float)fabs(dy);
    DisplaySettings display = driver->GetDisplaySettings();
    float w = (volatile float &)dx, h = (volatile float &)dy;
    if (w < 1.0f)
        w = 1.0f;
    if (h < 1.0f)
        h = 1.0f;

    float bx0 = x0, bx1 = x1, by0 = y0, by1 = y1;
    GViewport v;
    CopyViewport(v, viewport);
    int left = v.Left, top = v.Top, width = v.Width, height = v.Height;
    if (left < 0)
    {
        float clipped = (float)-left;
        bx0 = clipped * w / (float)width + bx0;
        if (-left >= width)
            v.Width = 0;
        else
            v.Width += left;
        v.Left = 0;
    }
    if (left + width > display.width)
    {
        bx1 = (float)(unsigned)(display.width - left) * w / (float)width + x0;
        v.Width = display.width - v.Left;
    }
    if (top < 0)
    {
        float clipped = (float)-top;
        by0 = clipped * h / (float)height + by0;
        if (-top >= height)
            v.Height = 0;
        else
            v.Height += top;
        v.Top = 0;
    }
    if (top + height > display.height)
    {
        by1 = (float)(unsigned)(display.height - top) * h / (float)height + y0;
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
            DeviceViewport(deviceViewport)->Set(v.ScissorLeft, v.ScissorTop, v.ScissorWidth, v.ScissorHeight, 0, 0);

        double xscale = w / v.Width;
        bx0 = (v.ScissorLeft - v.Left) * xscale + bx0;
        double yscale = h / v.Height;
        by0 = (v.ScissorTop - v.Top) * yscale + by0;
        w = v.ScissorWidth * xscale;
        h = v.ScissorHeight * yscale;
    }
    else if (!useFixedViewport)
    {
        DeviceViewport(deviceViewport)->Set(v.Left, v.Top, v.Width, v.Height, 0, 0);
    }
    if (useFixedViewport)
        DeviceViewport(deviceViewport)->Set(fixedViewportLeft, fixedViewportTop, this->width, this->height, 0, 0);
    driver->ApplyViewport(DeviceViewport(deviceViewport));

    matrix.SetIdentity();
    matrix.M_[0][0] = (float)(2.0 / w);
    matrix.M_[1][1] = (float)(-2.0 / h);
    float halfPixelX =
        DeviceViewport(deviceViewport)->GetWidth() > 0 ? 1.0f / DeviceViewport(deviceViewport)->GetWidth() : 0.0f;
    float halfPixelY =
        DeviceViewport(deviceViewport)->GetHeight() > 0 ? 1.0f / DeviceViewport(deviceViewport)->GetHeight() : 0.0f;
    double x = (float &)bx0;
    matrix.M_[0][2] = -1.0 - x * matrix.M_[0][0] - halfPixelX;
    double m11 = (volatile float &)matrix.M_[1][1];
    matrix.M_[1][2] = 1.0f - m11 * by0 + halfPixelY;
    matrix.Prepend(userMatrix);

    blendStack.clear();
    blendStack.reserve(16);

    blendMode = 0;
    driver->SetRenderState(11, 1);
    ApplyBlendMode(blendMode);
    driver->SetRenderState(4, 0);
    float bias = -0.5f;
    sampleModeStage0 = 1;
    sampleModeStage1 = 1;
    driver->SetSamplerState(0, 4, 7);
    driver->SetSamplerState(0, 3, 7);
    driver->SetSamplerState(0, 5, 7);
    driver->SetSamplerState(1, 4, 7);
    driver->SetSamplerState(1, 3, 7);
    driver->SetSamplerState(1, 5, 7);
    driver->SetSamplerState(0, 6, *(int *)&bias);
    driver->SetRenderState(3, 0);
    driver->SetRenderState(0, 0);
    driver->SetRenderState(0x1d, 0);
    driver->SetRenderState(0x22, 0);
    driver->SetRenderState(0x20, 15);
    driver->SetRenderState(0x13, 0);
    driver->SetRenderState(7, 0x17);
    driver->SetRenderState(8, 0x21);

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
        int i = static_cast<int>(blendStack.size()) - 1;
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

// FUNCTION: 0x00A216B0
inline Renderer::ScaleformRenderer::ShaderRecord::~ShaderRecord()
{
}

// FUNCTION: 0x00A216C0
Renderer::ScaleformRenderer::~ScaleformRenderer()
{
    GLock::Locker guard(&lock);
    while (textures.pNext != &textures)
        static_cast<GTextureD3D9Impl *>(textures.pNext)->RemoveFromRenderer();
}

// From
// src/Rendering/0x00A217F0_Renderer_ScaleformRenderer_ShaderRecord_ShaderRecord.cpp
// FUNCTION: 0x00A217F0
inline Renderer::ScaleformRenderer::ShaderRecord::ShaderRecord() : handle(0)
{
}

// FUNCTION: 0x00A21800
void Renderer::ScaleformRenderer::ReleaseShaders()
{
    VertexShaderRecord *vertex = shaderSlotsB;
    int n = 5;
    do
    {
        vertex->handle = 0;
        ++vertex;
        n = n - 1;
    } while (n != 0);

    PixelShaderRecord *pixel = vertexShaders;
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

    bool flag = true;
    Graphics::MaterialShaderManager *mgr;
    ECBase::ECString name;
    mgr = Graphics::MaterialShaderManager::Get();
    const wchar_t **p = s_vertexShaderNames;
    VertexShaderRecord *vslot = &shaderSlotsB[0];
    do
    {
        name.Assign(*p);
        vslot->handle = mgr->GetVertexShader(name);
        if (vslot->handle.target == 0)
        {
            flag = false;
            break;
        }
        Graphics::MaterialVertexShader *vs = static_cast<Graphics::MaterialVertexShader *>(vslot->handle.Get());
        vslot->shader = vs->GetDeviceShader();
        vslot->texgenX[0] = driver->vfunction70(vslot->shader, ECBase::PoolCharString("texgenx0", 8));
        vslot->texgenY[0] = driver->vfunction70(vslot->shader, ECBase::PoolCharString("texgeny0", 8));
        vslot->texgenX[1] = driver->vfunction70(vslot->shader, ECBase::PoolCharString("texgenx1", 8));
        vslot->texgenY[1] = driver->vfunction70(vslot->shader, ECBase::PoolCharString("texgeny1", 8));
        vslot->primaryParam = driver->vfunction70(vslot->shader, ECBase::PoolCharString("mvp", 3));
        p += 1;
        vslot += 1;
    } while ((int)p < (int)(s_vertexShaderNames + 5));

    p = s_pixelShaderNames;
    PixelShaderRecord *pslot = &vertexShaders[1];
    do
    {
        name.Assign(*p);
        pslot->handle = mgr->GetPixelShader(name);
        if (pslot->handle.target == 0)
        {
            flag = false;
            break;
        }
        Graphics::MaterialPixelShader *ps = static_cast<Graphics::MaterialPixelShader *>(pslot->handle.Get());
        pslot->shader = ps->GetDeviceShader();
        pslot->primaryParam = driver->vfunction70(pslot->shader, ECBase::PoolCharString("cmul", 4));
        pslot->colorAddParam = driver->vfunction70(pslot->shader, ECBase::PoolCharString("cadd", 4));
        pslot->texture0 = driver->vfunction70(pslot->shader, ECBase::PoolCharString("cAtlasOffsetScale0", 0x12));
        pslot->texture1 = driver->vfunction70(pslot->shader, ECBase::PoolCharString("cAtlasOffsetScale1", 0x12));
        p += 1;
        pslot += 1;
    } while ((int)p < (int)(s_pixelShaderNames + 6));

    if (!flag)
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
Renderer::ScaleformRenderer::ScaleformRenderer() : statTriangles(0), statLines(0), statPrimitives(0), unk238(0)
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
    deviceViewport = reinterpret_cast<int>(currentDriver->CreateViewport());
    unk1B0 = 0;
    unk1B1 = 0;
    unk1B3 = 0;
    unk1B2 = 0;
    stencilRef = 0;
    maxStencilRef = 0;
    currentShader = -1;
    currentPixelShader = 0;
    unk3C = 0;
    sampleModeStage0 = 0;
    sampleModeStage1 = 0;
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
