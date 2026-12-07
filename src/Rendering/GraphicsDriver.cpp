// Consolidated Graphics::GraphicsDriver translation unit, functions in exe order (0x0041D430..0x0053ACD0).

// MSVC 8's intrinsic declarations conflict with the Windows SDK prototypes.
#include "PCH/GraphicsPCH.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/SwapChain.h"
#include "Graphics/RenderTarget.h"
#include "Graphics/Texture2D.h"
#include "Graphics/LockedRect.h"
#include "D3DDriver/D3DPixelShader.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DViewport.h"
#include "ECBase/ECString.h"
#include "Eclipse/IGraphicsInternal.h"
#include "GraphicsStructures/FontGlyphBatch.h"
#include <math.h>
#include <string.h>
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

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
    g_graphics->SetFlag_0xCB(presented);
}

// FUNCTION: 0x0053A7E0
void Graphics::GraphicsDriver::PresentSurfaceRect(SwapChain *swapChain, int left, int right, int top, int bottom,
                                                  HWND__ *window)
{
    bool presented = swapChain->PresentSurfaceRect(left, right, top, bottom, window);
    g_graphics->SetFlag_0xCB(presented);
}

// FUNCTION: 0x0053A820
void Graphics::GraphicsDriver::ApplyViewport(void *object)
{
    static_cast<D3DDriver::D3DViewport *>(object)->Apply();
}

// FUNCTION: 0x0053A830
int Graphics::GraphicsDriver::vfunction69(
    void *object, const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &name)
{
    // The executable identifies the operation by slot 10. The object's interface
    // is still unnamed.
    typedef int(__thiscall * ObjectOperation)(
        void *, const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &);
    ObjectOperation *operations = *static_cast<ObjectOperation **>(object);
    return operations[10](object, name);
}

// FUNCTION: 0x0053A850
void Graphics::GraphicsDriver::SetTexture(void *texture, int stage)
{
    static_cast<TextureInternal *>(texture)->BindToStage(stage);
}

// Slot 72; slot 70 (vfunction70, a shader's slot 2) compiles to the same body.
// FUNCTION: 0x0053A870
void Graphics::GraphicsDriver::vfunction72(void *texture, int sampler)
{
    static_cast<TextureInternal *>(texture)->BindToStageIfValid(sampler);
}

// The pixel and vertex shader interfaces use the same slots for these setters.
// FUNCTION: 0x0053A890
void Graphics::GraphicsDriver::SetShaderParameterScalar(Shader *param, int index, const float *data)
{
    static_cast<PixelShader *>(param)->SetParameterScalar(index, reinterpret_cast<int>(data));
}

// FUNCTION: 0x0053A8B0
void Graphics::GraphicsDriver::SetShaderParameterFloat4(Shader *param, int index, float *data)
{
    static_cast<PixelShader *>(param)->SetParameterVector2(index, data);
}

// FUNCTION: 0x0053A8D0
void Graphics::GraphicsDriver::SetShaderParameterVector(Shader *param, int index, const float *data)
{
    static_cast<PixelShader *>(param)->SetParameterVector(index, data);
}

// FUNCTION: 0x0053A8F0
void Graphics::GraphicsDriver::SetShaderParameterMatrix(Shader *param, int index, const float *data)
{
    static_cast<PixelShader *>(param)->SetParameterMatrix(index, reinterpret_cast<int>(data));
}

// FUNCTION: 0x0053A910
void Graphics::GraphicsDriver::SetShaderParameterBool(Shader *param, int index, bool value)
{
    static_cast<PixelShader *>(param)->SetParameterBool(index, value);
}

// FUNCTION: 0x0053A930
void Graphics::GraphicsDriver::SetShaderParameterData(Shader *param, int index, void *data, int size)
{
    static_cast<PixelShader *>(param)->SetParameterData(reinterpret_cast<D3DDriver::ShaderParameter *>(index), data,
                                                        size);
}

// FUNCTION: 0x0053A950
void Graphics::GraphicsDriver::vfunction91(Texture2D *texture, int level, int *rect, LockedRect *locked, int)
{
    texture->GetDynamicData(level, rect, locked);
}

// FUNCTION: 0x0053A970
GraphicsStructures::FontGlyphBatch *Graphics::GraphicsDriver::CreateFontGlyphBatch(const ECBase::ECString *name,
                                                                                   int sizeA, int sizeB, int flags)
{
    return new GraphicsStructures::FontGlyphBatch(*name, this, sizeA, sizeB, flags);
}

// FUNCTION: 0x0053AA00
void *Graphics::GraphicsDriver::LockBuffer(RenderStream *buffer, unsigned int offset, unsigned int size,
                                           unsigned int flags)
{
    D3DDriver::D3DVertexStream *stream = static_cast<D3DDriver::D3DVertexStream *>(buffer);
    if ((flags & 2) != 0 && !stream->t.flag)
    {
        stream->t.c = flags;
        stream->t.a = size;
        stream->t.b = offset;
        return static_cast<char *>(stream->GetShadowCopy()) + offset;
    }
    return stream->Lock(offset, size, flags);
}

// FUNCTION: 0x0053AA50
void Graphics::GraphicsDriver::UnlockBuffer(RenderStream *buffer)
{
    D3DDriver::D3DVertexStream *stream = static_cast<D3DDriver::D3DVertexStream *>(buffer);
    if ((stream->t.c & 2) != 0 && !stream->t.flag)
    {
        stream->t.c = 0;
        stream->t.b = 0;
        stream->t.a = 0;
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
void Graphics::GraphicsDriver::UploadTextureLevel(Texture2D *texture, int level, int *rect, LockedRect *source,
                                                  unsigned int flags)
{
    LockedRect locked;
    texture->LockLevel(level, rect, &locked, flags);
    memcpy(locked.bits, source->bits, texture->lockedSpan);
    texture->UnlockLevel(level);
}

// FUNCTION: 0x0053AB10
void Graphics::GraphicsDriver::ApplyBrightnessContrastGamma(float brightness, float contrast, float gamma)
{
    unsigned short ramp[256];
    float a = (float)(contrast * 0.5235987901687622 + 0.7853981852531433);
    volatile float t = (float)tan((double)a);
    contrast = t;
    float invGamma = (float)(1.0 / gamma);
    unsigned int i = 0;
    do
    {
        float x = (float)i;
        x = (float)(x / 255.0);
        float p = (float)pow((double)x, (double)invGamma);
        float v = (float)((p - 0.5) * contrast + 0.5 + brightness);
        v = (v > 0.0f ? v : 0.0f) < 1.0f ? (v > 0.0f ? v : 0.0f) : 1.0f;
        ramp[i] = (unsigned short)(int)(v * 65535.0);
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
int Graphics::GraphicsDriver::vfunction70(
    void *object, const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &name)
{
    typedef int(__thiscall * ObjectOperation)(
        void *, const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &);
    ObjectOperation *operations = *static_cast<ObjectOperation **>(object);
    return operations[2](object, name);
}

// the exe folds this trivial body with bytes 33c0c3cccccc (0x004137B0)
void *Graphics::GraphicsDriver::GetDevice()
{
    return 0;
}

// the exe folds this trivial body with bytes 33c0c3cccccc (0x004137B0)
void *Graphics::GraphicsDriver::GetUmbraRenderer()
{
    return 0;
}

// the exe folds this trivial body with bytes c20400cccccc (0x00455850)
void Graphics::GraphicsDriver::DestroyUmbraRenderer(void *)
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
