#pragma once

namespace Graphics {
class RenderTarget;
class GraphicsCapabilitiesDriver;

// The graphics driver interface: vftable 0x00B2DF1C (most slots pure), overridden by D3DDriver::D3DGraphicsDriver
// (vftable 0x00B2E174) and Renderer::ThreadedGraphicsDriver (vftable 0x00B5834C). The slot names are the address
// library's names for those overrides; parameters are declared only for the slots code in this project calls
// (the rest are `()`, their real parameters not read yet). Slot offsets are written beside each.
class GraphicsDriver {
public:
    virtual ~GraphicsDriver();                                            // 0x00
    virtual bool ToggleFullscreen();                                      // 0x04 (base: ReturnFalse)
    virtual bool SetDisplayMode();                                        // 0x08 (base: ReturnFalse_12)
    virtual void* CreateSwapChain(int a, int b, int c, int d, int e, int f) = 0;  // 0x0C (Renderer::Renderer 0x0045A7E0)
    virtual void* CreateDefaultSwapChain(int a) = 0;                     // 0x10
    virtual void DestroySwapChain() = 0;                                  // 0x14
    virtual void GetDisplaySettings(int* out) = 0;                        // 0x18 (CreateFullScreenQuad 0x00457B40)
    virtual void vfunction7() = 0;                                        // 0x1C
    virtual void vfunction8();                                            // 0x20 (base: NoOp)
    virtual void vfunction9();                                            // 0x24 (base: NoOp)
    virtual void Present() = 0;                                           // 0x28
    virtual void Clear(void* flags) = 0;                                  // 0x2C (ClearTargets 0x00456D20)
    virtual void SetClearColor(float r, float g, float b, float a) = 0;   // 0x30
    virtual void SetClearDepth(float depth) = 0;                        // 0x34
    virtual void SetClearStencil(int stencil) = 0;                      // 0x38
    virtual void* CreateViewport() = 0;                                   // 0x3C
    virtual void DestroyViewport(void* viewport) = 0;                               // 0x40
    virtual void SetScissorRect() = 0;                                    // 0x44
    virtual void BeginScene() = 0;                                        // 0x48
    virtual void EndScene() = 0;                                          // 0x4C
    virtual void IsInScene() = 0;                                         // 0x50
    virtual void* CreateVertexStream(float* vertices, int size, int count, int a, int b, int c) = 0;  // 0x54
    virtual void CreateIndexStream() = 0;                                 // 0x58
    virtual void DestroyStream(void* stream) = 0;                         // 0x5C (Startup/Shutdown 0x00458720)
    virtual void CreateIndexedBatch() = 0;                                // 0x60
    virtual void* CreateBatch(void* list, int a, int b, int c, void* elements, int d) = 0;  // 0x64
    virtual void CreateBatchWithPrimitive() = 0;                          // 0x68
    virtual void DestroyBatch(void* batch) = 0;                           // 0x6C
    virtual void DrawBatch() = 0;                                         // 0x70
    virtual void DrawBatchRange() = 0;                                    // 0x74
    virtual void DrawBatchIndexedRange() = 0;                             // 0x78
    virtual void CreateEffectFromMemory() = 0;                            // 0x7C
    virtual void CreatePixelShaderFromSource() = 0;                       // 0x80
    virtual void CreatePixelShaderFromBytecode() = 0;                     // 0x84
    virtual void CreateVertexShaderFromSource() = 0;                      // 0x88
    virtual void CreateVertexShaderFromBytecode() = 0;                    // 0x8C
    virtual void DestroyShader() = 0;                                     // 0x90
    virtual void SetPixelShader() = 0;                                    // 0x94
    virtual void SetVertexShader() = 0;                                   // 0x98
    virtual void SetRenderState(unsigned int state, unsigned int value) = 0;                                  // 0x9C
    virtual void SetSamplerStateUnchecked() = 0;                          // 0xA0
    virtual void SetSamplerState() = 0;                                   // 0xA4
    virtual GraphicsCapabilitiesDriver* vfunction42() = 0;                                     // 0xA8
    virtual void CreateTexture2D() = 0;                                   // 0xAC
    virtual void CreateTextureCubeMap() = 0;                              // 0xB0
    virtual void CreateVolumeTexture() = 0;                               // 0xB4
    virtual void CreateVolumeTextureFromMemory() = 0;                     // 0xB8
    virtual void SetTextureLoadSize() = 0;                                // 0xBC
    virtual void CreateTextureFromMemory() = 0;                           // 0xC0
    virtual void DestroyTexture() = 0;                                    // 0xC4
    virtual void UpdateTexture() = 0;                                     // 0xC8
    virtual void CopyBackBufferToSurface() = 0;                           // 0xCC
    virtual RenderTarget* CreateBackBufferRenderTarget(int a, int b) = 0; // 0xD0
    virtual void CreateTextureRenderTarget() = 0;                         // 0xD4
    virtual void DestroyRenderTarget(void* target) = 0;                   // 0xD8
    virtual void UnbindRenderTarget() = 0;                                // 0xDC
    virtual void StretchRect() = 0;                                       // 0xE0
    virtual void CreateFontGlyphBatch();                                  // 0xE4 (0x0053A970)
    virtual void DestroyFontGlyphBatch();                                 // 0xE8 (0x0053AC50)
    virtual void PackColor() = 0;                                         // 0xEC
    virtual void GetClearColor(float* r, float* g, float* b, float* a);   // 0xF0 (0x0041D430)
    virtual void ExtractMeshData();                                       // 0xF4 (0x00868150)
    virtual void GetDevice();                                             // 0xF8 (base: ReturnZero)
    virtual void vfunction62();                                           // 0xFC (base: ReturnThis)
    virtual void BindSwapSurface();                                       // 0x100 (0x0053A7A0)
    virtual void PresentSurfaceRect();                                    // 0x104 (0x0053A7E0)
    virtual void PresentSurface();                                        // 0x108 (0x0053A7B0)
    virtual void SetRenderTargetTexture(RenderTarget* target, int a, int b, int c);  // 0x10C (0x0053AA80)
    virtual void vfunction68();                                           // 0x110 (0x0053A820)
    virtual void vfunction69();                                           // 0x114 (0x0053A830)
};
GraphicsDriver* GetSubmitDriver();  // the driver the submit side draws through
}
