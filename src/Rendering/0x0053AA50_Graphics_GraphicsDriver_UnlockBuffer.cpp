class BufferStandIn {
public:
    virtual ~BufferStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    unsigned char unk18;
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
    virtual void DestroyFontGlyphBatch(void *batch);
    virtual void PackColor();
    virtual void GetClearColor();
    virtual void LoadMeshFromXFile();
    virtual void GetDevice();
    virtual void vfFC();
    virtual void BindSwapSurface(void *surface);
    virtual void PresentSurfaceRect(void *surface, int a, int b, int c, int d, int e);
    virtual void PresentSurface(void *surface);
    virtual void SetRenderTargetTexture(void *texture, int stage, int flagA, int flagB);
    virtual void vfunction68(void *object);
    virtual void vfunction69(void *object, int arg);
    virtual void vfunction70(void *object, int value);
    virtual void SetTexture(void *texture, int stage);
    virtual void vfunction72();
    virtual void SetShaderConstants();
    virtual void SetShaderParameterBool(void *param, int index, int value);
    virtual void SetShaderParameterMatrix(void *param, int index, float *matrix);
    virtual void SetShaderParameterVector(void *param, int index, float *vector);
    virtual void SetShaderParameterFloat4(void *param, int index, float *values);
    virtual void SetShaderParameterScalar(void *param, int index, unsigned int value);
    virtual void SetShaderParameterData(void *param, int index, void *data, int size);
    virtual void SetVertexShaderConstantsFloat();
    virtual void SetVertexShaderConstantsInt();
    virtual void SetPixelShaderConstantsFloat();
    virtual void SetPixelShaderConstantsInt();
    virtual void SaveToFile();
    virtual void SaveToFileOther();
    virtual void LockBuffer();
    virtual void UnlockBuffer(void *buffer);
};

}

// FUNCTION: 0x0053AA50
void Graphics::GraphicsDriver::UnlockBuffer(void *buffer)
{
    BufferStandIn *b = (BufferStandIn *)buffer;
    if ((b->unk14 & 2) != 0 && b->unk18 == 0) {
        b->unk14 = 0;
        b->unk10 = 0;
        b->unk0C = 0;
        return;
    }
    b->slot3();
}
