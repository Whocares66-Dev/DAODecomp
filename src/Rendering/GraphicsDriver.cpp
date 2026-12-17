// Consolidated Graphics::GraphicsDriver translation unit, functions in exe order (0x0041D430..0x0053ACD0).

#include "PCH/GraphicsPCH.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/SwapChain.h"
#include "Graphics/RenderTarget.h"
#include "Graphics/Texture2D.h"
#include "Graphics/LockedRect.h"
#include "D3DDriver/D3DPixelShader.h"
#include "Graphics/LockFlags.h"
#include "Graphics/RenderStream.h"
#include "D3DDriver/D3DViewport.h"
#include "ECBase/ECString.h"
#include "Eclipse/IGraphicsInternal.h"
#include "GraphicsStructures/FontGlyphBatch.h"
#include <math.h>
#include <string.h>

extern Eclipse::IGraphicsInternal *g_graphics;

// FUNCTION: 0x0041D430
void Graphics::GraphicsDriver::GetClearColor(float *r, float *g, float *b, float *a)
{
}

// FUNCTION: 0x0053A7A0
void Graphics::GraphicsDriver::BindSwapSurface(SwapChain *swapChain)
{
    swapChain->BindSwapSurface();
}

// FUNCTION: 0x0053A7B0
void Graphics::GraphicsDriver::PresentSurface(SwapChain *swapChain)
{
    bool presented = swapChain->Present();
    g_graphics->SetDeviceReady(presented);
}

// FUNCTION: 0x0053A7E0
void Graphics::GraphicsDriver::PresentSurfaceRect(SwapChain *swapChain, int left, int right, int top, int bottom,
                                                  HWND__ *window)
{
    bool presented = swapChain->PresentSurfaceRect(left, right, top, bottom, window);
    g_graphics->SetDeviceReady(presented);
}

// FUNCTION: 0x0053A820
void Graphics::GraphicsDriver::ApplyViewport(IViewport *viewport)
{
    viewport->Apply();
}

// FUNCTION: 0x0053A830
int Graphics::GraphicsDriver::vfunction69(
    PixelShader *shader, const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &name)
{
    return shader->GetParameterRegisterByName(name);
}

// FUNCTION: 0x0053A850
void Graphics::GraphicsDriver::SetTexture(TextureInternal *texture, int stage)
{
    texture->BindToStage(stage);
}

// Slot 72; slot 70 (vfunction70, a shader's slot 2) compiles to the same body.
// FUNCTION: 0x0053A870
void Graphics::GraphicsDriver::vfunction72(TextureInternal *texture, int sampler)
{
    texture->BindToStageIfValid(sampler);
}

// The pixel and vertex shader interfaces use the same slots for these setters.
// FUNCTION: 0x0053A890
void Graphics::GraphicsDriver::SetShaderParameterScalar(Shader *shader, D3DDriver::ShaderParameter *parameter,
                                                        const float *data)
{
    shader->SetParameterScalar(parameter, data);
}

// FUNCTION: 0x0053A8B0
void Graphics::GraphicsDriver::SetShaderParameterFloat4(Shader *shader, D3DDriver::ShaderParameter *parameter,
                                                        float *data)
{
    shader->SetParameterVector2(parameter, data);
}

// FUNCTION: 0x0053A8D0
void Graphics::GraphicsDriver::SetShaderParameterVector(Shader *shader, D3DDriver::ShaderParameter *parameter,
                                                        const float *data)
{
    shader->SetParameterVector(parameter, data);
}

// FUNCTION: 0x0053A8F0
void Graphics::GraphicsDriver::SetShaderParameterMatrix(Shader *shader, D3DDriver::ShaderParameter *parameter,
                                                        const float *data)
{
    shader->SetParameterMatrix(parameter, data);
}

// FUNCTION: 0x0053A910
void Graphics::GraphicsDriver::SetShaderParameterBool(Shader *shader, D3DDriver::ShaderParameter *parameter, bool value)
{
    shader->SetParameterBool(parameter, value);
}

// FUNCTION: 0x0053A930
void Graphics::GraphicsDriver::SetShaderParameterData(Shader *shader, D3DDriver::ShaderParameter *parameter,
                                                      const void *data, unsigned int size)
{
    shader->SetParameterData(parameter, data, size);
}

// FUNCTION: 0x0053A950
void Graphics::GraphicsDriver::LockTexture(Texture2D *texture, int level, const tagRECT *rect, LockedRect *locked, int)
{
    texture->GetDynamicData(level, rect, locked);
}

// FUNCTION: 0x0053A970
GraphicsStructures::FontGlyphBatch *Graphics::GraphicsDriver::CreateFontGlyphBatch(const ECBase::ECString *name,
                                                                                   int height, int width, int flags)
{
    return new GraphicsStructures::FontGlyphBatch(*name, this, height, width, flags);
}

// FUNCTION: 0x0053AA00
void *Graphics::GraphicsDriver::LockBuffer(RenderStream *stream, unsigned int offset, unsigned int size,
                                           unsigned int flags)
{
    if ((flags & Graphics::LockReadOnly) != 0 && !stream->lockState.shadowCopyStale)
    {
        stream->lockState.flags = flags;
        stream->lockState.size = size;
        stream->lockState.offset = offset;
        return stream->GetShadowCopy() + offset;
    }
    return stream->Lock(offset, size, flags);
}

// FUNCTION: 0x0053AA50
void Graphics::GraphicsDriver::UnlockBuffer(RenderStream *stream)
{
    if ((stream->lockState.flags & Graphics::LockReadOnly) != 0 && !stream->lockState.shadowCopyStale)
    {
        stream->lockState.flags = 0;
        stream->lockState.offset = 0;
        stream->lockState.size = 0;
        return;
    }
    stream->Unlock();
}

// FUNCTION: 0x0053AA80
void Graphics::GraphicsDriver::SetRenderTargetTexture(RenderTarget *target, int index, bool a, bool b)
{
    target->BindAsRenderTarget(index, a, b);
    target->flags |= 0x100;
}

// FUNCTION: 0x0053AAB0
void Graphics::GraphicsDriver::UploadTextureLevel(Texture2D *texture, int level, const tagRECT *rect,
                                                  LockedRect *source, unsigned int flags)
{
    LockedRect locked;
    texture->LockLevel(level, rect, &locked, flags);
    memcpy(locked.pBits, source->pBits, texture->lockedSpan);
    texture->UnlockLevel(level);
}

// FUNCTION: 0x0053AB10
void Graphics::GraphicsDriver::ApplyBrightnessContrastGamma(float brightness, float contrast, float gamma)
{
    unsigned short ramp[256];
    float a = static_cast<float>(contrast * 0.5235987901687622 + 0.7853981852531433);
    contrast = tan(a);
    float invGamma = static_cast<float>(1.0 / gamma);
    unsigned int i = 0;
    do
    {
        float x = static_cast<float>(i) / 255.0f;
        float p = static_cast<float>(pow(static_cast<double>(x), static_cast<double>(invGamma)));
        float v = static_cast<float>((p - 0.5) * contrast + 0.5 + brightness);
        v = (v > 0.0f ? v : 0.0f) < 1.0f ? (v > 0.0f ? v : 0.0f) : 1.0f;
        ramp[i] = static_cast<unsigned short>(v * 65535.0);
    } while (++i < 0x100);
    SetGammaRamp(ramp, ramp, ramp);
}

// FUNCTION: 0x0053AC50
void Graphics::GraphicsDriver::DestroyFontGlyphBatch(GraphicsStructures::FontGlyphBatch *batch)
{
    delete batch;
}

// FUNCTION: 0x0053AC70
void Graphics::GraphicsDriver::SaveToFile(SwapChain *swapChain, const ECBase::ECString &path, int format, int mode,
                                          Rect rect, ECFileAccess::ImageTextInfo *info, bool asynchronous)
{
    const wchar_t *name = path.c_str();
    swapChain->SaveToFile(name, format, mode, rect, info, asynchronous, -1);
}

// FUNCTION: 0x0053ACD0
void Graphics::GraphicsDriver::SaveToFileOther(RenderTarget *target, const ECBase::ECString &path, int format,
                                               Rect rect, ECFileAccess::ImageTextInfo *info)
{
    const wchar_t *name = path.c_str();
    target->SaveToFile(name, format, rect, info);
}

// the exe folds this body with vfunction72 (0x0053A870)
D3DDriver::ShaderParameter *Graphics::GraphicsDriver::vfunction70(
    Shader *shader, const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &name)
{
    return shader->GetParameterByName(name);
}

// the exe folds this trivial body with bytes 33c0c3cccccc (0x004137B0)
IDirect3DDevice9 *Graphics::GraphicsDriver::GetDevice()
{
    return 0;
}

// the exe folds this trivial body with bytes 33c0c3cccccc (0x004137B0)
Renderer::IUmbraRenderer *Graphics::GraphicsDriver::GetUmbraRenderer()
{
    return 0;
}

// the exe folds this trivial body with bytes c20400cccccc (0x00455850)
void Graphics::GraphicsDriver::DestroyUmbraRenderer(Renderer::IUmbraRenderer *)
{
}

// the exe folds this trivial body with bytes c20400cccccc (0x00455850)
void Graphics::GraphicsDriver::SetMaxAnisotropy(int)
{
}

// the exe folds this trivial body with bytes c20c00cccccc (0x0048D0A0)
void Graphics::GraphicsDriver::SetGammaRamp(const unsigned short *, const unsigned short *, const unsigned short *)
{
}

// the exe folds this trivial body with bytes c3cccccccccc (0x005BDCF0)
void Graphics::GraphicsDriver::FlushUmbraLines()
{
}

// the exe folds this trivial body with bytes c3cccccccccc (0x005BDCF0)
void Graphics::GraphicsDriver::vfunction8()
{
}

// the exe folds this trivial body with bytes c3cccccccccc (0x005BDCF0)
void Graphics::GraphicsDriver::vfunction9()
{
}

// the exe folds this trivial body with bytes b001c3cccccc (0x004137C0)
bool Graphics::GraphicsDriver::ResetDevice()
{
    return 1;
}

// the exe folds this trivial body with bytes 32c0c20c00cc (0x004137D0)
bool Graphics::GraphicsDriver::SetDisplayMode(int *, int *, bool)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c3cccccc (0x005C5E80)
bool Graphics::GraphicsDriver::ToggleFullscreen()
{
    return 0;
}

// the exe folds this trivial body with bytes 8bc1c3cccccc (0x0079AF30)
Graphics::GraphicsDriver *Graphics::GraphicsDriver::GetWrappedDriver()
{
    return this;
}

// the exe folds this trivial body with bytes b801000000c3 (0x0079B310)
int Graphics::GraphicsDriver::GetMaxAnisotropy()
{
    return 1;
}

// the exe folds this trivial body with GFxSpriteDef::GetWidth (0x0096BDE0)
float Graphics::GraphicsDriver::GetAspectCorrection()
{
    return 1.0f;
}
