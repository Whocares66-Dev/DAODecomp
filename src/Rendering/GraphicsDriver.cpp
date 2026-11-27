#include "Graphics/GraphicsDriver.h"
#include "Graphics/SwapChain.h"
#include "Graphics/RenderTarget.h"
#include "Graphics/Texture2D.h"
#include "Graphics/LockedRect.h"
#include "Eclipse/IGraphicsInternal.h"
#include <math.h>
#include <string.h>

extern Eclipse::IGraphicsInternal* g_graphics;

class ShaderParamStandIn {
public:
    virtual ~ShaderParamStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3(int index, void *data, int size);
};

// FUNCTION: 0x0041D430
void Graphics::GraphicsDriver::GetClearColor(float* r, float* g, float* b, float* a)
{
}

// FUNCTION: 0x0053A7A0
void Graphics::GraphicsDriver::BindSwapSurface(void* surface)
{
    ((SwapChain*)surface)->BindSwapSurface();
}

// FUNCTION: 0x0053A7B0
void Graphics::GraphicsDriver::PresentSurface(void* surface)
{
    bool presented = ((SwapChain*)surface)->Present();
    g_graphics->SetFlag_0xCB(presented);
}

// FUNCTION: 0x0053A7E0
void Graphics::GraphicsDriver::PresentSurfaceRect(void* surface, int a, int b, int c, int d, int e)
{
    bool presented = ((SwapChain*)surface)->PresentSurfaceRect(a, b, c, d, (HWND)e);
    g_graphics->SetFlag_0xCB(presented);
}

// FUNCTION: 0x0053A930
void Graphics::GraphicsDriver::SetShaderParameterData(void *param, int index, void *data, int size)
{
    ((ShaderParamStandIn *)param)->slot3(index, data, size);
}

// FUNCTION: 0x0053A950
void Graphics::GraphicsDriver::vfunction91(void* texture, void* a2, void* a3, void* a4, void* a5)
{
    ((Texture2D*)texture)->GetDynamicData((int)a2, (int*)a3, (LockedRect*)a4);
}

// FUNCTION: 0x0053AA80
void Graphics::GraphicsDriver::SetRenderTargetTexture(RenderTarget* target, int index, bool a, bool b)
{
    target->BindAsRenderTarget(index, a, b);
    target->flags |= 0x100;
}

// FUNCTION: 0x0053AAB0
void Graphics::GraphicsDriver::UploadTextureLevel(void* texture, int level, int* rect, int unused, void* data)
{
    Texture2D* tex = (Texture2D*)texture;
    LockedRect locked;
    tex->LockLevel(level, rect, &locked, (unsigned)data);
    memcpy(locked.bits, ((LockedRect*)unused)->bits, tex->lockedSpan);
    tex->UnlockLevel(level);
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
    do {
        float x = (float)i;
        x = (float)(x / 255.0);
        float p = (float)pow((double)x, (double)invGamma);
        float v = (float)((p - 0.5) * contrast + 0.5 + brightness);
        v = (v > 0.0f ? v : 0.0f) < 1.0f ? (v > 0.0f ? v : 0.0f) : 1.0f;
        ramp[i] = (unsigned short)(int)(v * 65535.0);
    } while (++i < 0x100);
    SetGammaRamp((const int*)ramp, (const int*)ramp, (const int*)ramp);
}
