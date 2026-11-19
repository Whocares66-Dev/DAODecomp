// Candidate for 0x0053AC50 Graphics::GraphicsDriver::DestroyFontGlyphBatch.

namespace GraphicsStructures {
class FontGlyphBatch {
public:
    ~FontGlyphBatch();
};
}

namespace ECMemory {
void operator_delete(void *p);
}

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
    virtual void DestroyFontGlyphBatch(void *batch);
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
};

}

// FUNCTION: 0x0053AC50
void Graphics::GraphicsDriver::DestroyFontGlyphBatch(void *batch)
{
    if (batch != 0) {
        ((GraphicsStructures::FontGlyphBatch *)batch)->~FontGlyphBatch();
        ECMemory::operator_delete(batch);
    }
}
