#include <math.h>

namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver();
    virtual void ToggleFullscreen();
    virtual void SetDisplayMode();
    virtual void CreateSwapChain();
    virtual void CreateDefaultSwapChain();
    virtual void DestroySwapChain();
    virtual void GetDisplaySettings();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void Present();
    virtual void Clear();
    virtual void SetClearColor();
    virtual void SetClearDepth();
    virtual void SetClearStencil();
    virtual void CreateViewport();
    virtual void DestroyViewport();
    virtual void SetScissorRect();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void IsInScene();
    virtual void CreateVertexStream();
    virtual void CreateIndexStream();
    virtual void DestroyStream();
    virtual void CreateIndexedBatch();
    virtual void CreateBatch();
    virtual void CreateBatchWithPrimitive();
    virtual void DestroyBatch();
    virtual void DrawBatch();
    virtual void DrawBatchRange();
    virtual void DrawBatchIndexedRange();
    virtual void CreateEffectFromMemory();
    virtual void CreatePixelShaderFromSource();
    virtual void CreatePixelShaderFromBytecode();
    virtual void CreateVertexShaderFromSource();
    virtual void CreateVertexShaderFromBytecode();
    virtual void DestroyShader();
    virtual void SetPixelShader();
    virtual void SetVertexShader();
    virtual void SetRenderState();
    virtual void SetSamplerStateUnchecked();
    virtual void SetSamplerState();
    virtual void GetMesh();
    virtual void CreateTexture2D();
    virtual void CreateTextureCubeMap();
    virtual void CreateVolumeTexture();
    virtual void CreateVolumeTextureFromMemory();
    virtual void SetTextureLoadSize();
    virtual void CreateTextureFromMemory();
    virtual void DestroyTexture();
    virtual void UpdateTexture();
    virtual void CopyBackBufferToSurface();
    virtual void CreateBackBufferRenderTarget();
    virtual void CreateTextureRenderTarget();
    virtual void DestroyRenderTarget();
    virtual void UnbindRenderTarget();
    virtual void StretchRect();
    virtual void CreateFontGlyphBatch();
    virtual void DestroyFontGlyphBatch();
    virtual void PackColor();
    virtual void GetClearColor();
    virtual void LoadMeshFromXFile();
    virtual void GetDevice();
    virtual void vfFC();
    virtual void BindSwapSurface();
    virtual void PresentSurfaceRect();
    virtual void PresentSurface();
    virtual void SetRenderTargetTexture();
    virtual void vfunction68();
    virtual void vfunction69();
    virtual void vfunction70();
    virtual void SetTexture();
    virtual void vfunction72();
    virtual void SetShaderConstants();
    virtual void SetShaderParameterBool();
    virtual void SetShaderParameterMatrix();
    virtual void SetShaderParameterVector();
    virtual void SetShaderParameterFloat4();
    virtual void SetShaderParameterScalar();
    virtual void SetShaderParameterData();
    virtual void SetVertexShaderConstantsFloat();
    virtual void SetVertexShaderConstantsInt();
    virtual void SetPixelShaderConstantsFloat();
    virtual void SetPixelShaderConstantsInt();
    virtual void SaveToFile();
    virtual void SaveToFileOther();
    virtual void LockBuffer();
    virtual void UnlockBuffer();
    virtual void ResetDevice();
    virtual void GetUmbraRenderer();
    virtual void DestroyUmbraRenderer();
    virtual void vfunction91();
    virtual void UploadTextureLevel();
    virtual void SetGammaRamp(void *red, void *green, void *blue);
    void ApplyBrightnessContrastGamma(float brightness, float contrast, float gamma);
};
}

__forceinline static float UnsignedToFloat(unsigned int u)
{
    float f = (float)(int)u;
    if ((int)u < 0) {
        f = f + 4294967296.0f;
    }
    return f;
}


__forceinline float ClampValue(float v,float lo,float hi) { if(v>lo) { if(v<hi) return v; return hi; } return lo; }
__forceinline void ClampReference(float& v,float lo,float hi) { if(v>lo) { if(v<hi) {} else v=hi; } else v=lo; }
__forceinline const float& Minimum(const float& a,const float& b) { return a<b?a:b; }
__forceinline const float& Maximum(const float& a,const float& b) { return a>b?a:b; }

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
    SetGammaRamp(ramp, ramp, ramp);
}

