class SurfaceRectStandIn {
public:
    virtual ~SurfaceRectStandIn();
    virtual bool slot1(int a, int b, int c, int d, int e);
};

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
    virtual void UnbindRenderTarget(bool value);
    virtual void StretchRect();
    virtual void CreateFontGlyphBatch();
    virtual void DestroyFontGlyphBatch();
    virtual void PackColor();
    virtual void GetClearColor();
    virtual void LoadMeshFromXFile();
    virtual void GetDevice();
    virtual void vfFC();
    virtual void BindSwapSurface();
    virtual void PresentSurfaceRect(void *surface, int a, int b, int c, int d, int e);
    virtual void PresentSurface(void *surface);
};

}

extern Graphics::GraphicsDriver *g_graphics;

// FUNCTION: 0x0053A7E0
void Graphics::GraphicsDriver::PresentSurfaceRect(void *surface, int a, int b, int c, int d, int e)
{
    bool r = ((SurfaceRectStandIn *)surface)->slot1(a, b, c, d, e);
    g_graphics->UnbindRenderTarget(r);
}
