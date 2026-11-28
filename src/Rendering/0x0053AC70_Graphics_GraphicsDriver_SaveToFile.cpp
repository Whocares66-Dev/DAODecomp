struct Rect4
{
    int v0, v1, v2, v3;
};

struct WStr
{
    int pad0;
    const wchar_t *ptr; // +0x04
    int pad8[4];        // +0x08..+0x17
    unsigned capacity;  // +0x18
};

class SaveSink
{
  public:
    virtual ~SaveSink();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void Write(const wchar_t *name, void *target, int a4, Rect4 r, int a9, int a10, int flags);
};

namespace Graphics
{
class GraphicsDriver
{
  public:
    virtual ~GraphicsDriver();
    virtual void ToggleFullscreen();
    virtual void SetDisplayMode();
    virtual void CreateSwapChain();
    virtual void CreateDefaultSwapChain();
    virtual void DestroySwapChain();
    virtual void GetDisplaySettings();
    virtual void GetWindowHandle();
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
    virtual void ApplyViewport();
    virtual void vfunction69();
    virtual void SetTextureIfValid();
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
    virtual void SaveToFile(void *obj, WStr *path, void *target, int a4, Rect4 a5, int a9, int a10);
    virtual void SaveToFileOther();
};
} // namespace Graphics

// FUNCTION: 0x0053AC70
void Graphics::GraphicsDriver::SaveToFile(void *obj, WStr *path, void *target, int a4, Rect4 a5, int a9, int a10)
{
    const wchar_t *name = (path->capacity >= 8) ? path->ptr : (const wchar_t *)&path->ptr;
    ((SaveSink *)obj)->Write(name, target, a4, a5, a9, a10, -1);
}
