// Candidate for 0x0053ACD0 Graphics::GraphicsDriver::SaveToFileOther. Check:
// python tools/daocheck.py <this file>

struct Box16
{
    int v0;
    int v1;
    int v2;
    int v3;
};

class DriverStandIn
{
  public:
    virtual ~DriverStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *data, void *target, Box16 box, int a8);
};

class PathStandIn
{
  public:
    int unk0;
    void *data;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned int capacity;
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
    virtual void SaveToFile();
    virtual void SaveToFileOther(void *a1, void *path, void *target, Box16 box, int a8);
    virtual void LockBuffer();
    virtual void UnlockBuffer();
    virtual void ResetDevice();
    virtual void GetUmbraRenderer();
    virtual void DestroyUmbraRenderer();
    virtual void vfunction91(void *texture, int level, void *box, void *out, int unused);
};
} // namespace Graphics

// FUNCTION: 0x0053ACD0
void Graphics::GraphicsDriver::SaveToFileOther(void *a1, void *path, void *target, Box16 box, int a8)
{
    PathStandIn *p = (PathStandIn *)path;
    void *data;
    if (p->capacity >= 8)
        data = p->data;
    else
        data = &p->data;
    ((DriverStandIn *)a1)->slot5(data, target, box, a8);
}
