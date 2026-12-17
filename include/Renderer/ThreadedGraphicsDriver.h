#pragma once
// Renderer::ThreadedGraphicsDriver: the graphics driver the game thread talks
// to. It forwards creation and query calls to the wrapped driver (the D3D
// driver; a forwarding override is one `jmp`, its arguments untouched) and
// writes the state-changing calls as commands into a 6 MB ring
// (GraphicsCommandRing) that the render thread executes. Size 0xC, vftable
// 0x00B5834C (98 slots, the base's 98; slots 1, 2, 61, 88, 96 and 97 are the
// base's own). Constructor 0x00A221E0 (new 0x600018 for the ring), destructor
// 0x00A222D0.
#include "Graphics/GraphicsDriver.h"
#include "Renderer/GraphicsCommandRing.h"
struct IDirect3DTexture9;

// The render thread's id (0x00C2B58C): a call from it runs directly on the
// wrapped driver instead of queueing.
extern unsigned int g_renderThreadId;

namespace Renderer
{
class ThreadedGraphicsDriver : public Graphics::GraphicsDriver
{
  public:
    explicit ThreadedGraphicsDriver(Graphics::GraphicsDriver *wrappedDriver); // 0x00A221E0
    virtual ~ThreadedGraphicsDriver();                                        // 0x00A23CA0 (deleting),
                                                                              // 0x00A222D0

    virtual Graphics::SwapChain *CreateSwapChain(HWND__ *hwnd, int p2, int p3, bool p4, int p5,
                                                 bool p6);          // 0x00A21F10
    virtual Graphics::SwapChain *CreateDefaultSwapChain(bool p);    // 0x00A21F20
    virtual void DestroySwapChain(Graphics::SwapChain *swapChain);  // 0x00A22310
    virtual DisplaySettings GetDisplaySettings();                   // 0x00A22040
    virtual HWND__ *GetWindowHandle();                              // 0x00A22060
    virtual void vfunction8();                                      // 0x00A22280
    virtual void vfunction9();                                      // 0x00A22290
    virtual bool Present();                                         // 0x00A228C0
    virtual void Clear(unsigned int flags);                         // 0x00A22790
    virtual void SetClearColor(float r, float g, float b, float a); // 0x00A22920
    virtual void SetClearDepth(float depth);                        // 0x00A22A20
    virtual void SetClearStencil(unsigned int stencil);             // 0x00A22AB0
    virtual Graphics::IViewport *CreateViewport();                  // 0x00A21F30
    virtual void DestroyViewport(Graphics::IViewport *viewport);    // 0x00A223A0
    virtual void SetScissorRect(const tagRECT *rect);               // 0x00A22B40
    virtual void BeginScene();                                      // 0x00A22800
    virtual void EndScene();                                        // 0x00A22860
    virtual bool IsInScene();                                       // 0x00A220A0
    virtual Graphics::VertexRenderStream *CreateVertexStream(const void *data, unsigned int size, unsigned int flags,
                                                             int frequency, bool instanceData,
                                                             bool indexedData); // 0x00A21F40
    virtual Graphics::IndexRenderStream *CreateIndexStream(const void *initial, unsigned int size, unsigned int flags,
                                                           unsigned int formatIndex); // 0x00A21F50
    virtual void DestroyStream(Graphics::RenderStream *stream);                       // 0x00A22430
    virtual Graphics::Batch *CreateIndexedBatch(Graphics::RenderStream *indexBuffer,
                                                ECBase::ECDynArray< ::Renderer::VertexStreamEntry> *streams,
                                                unsigned int indexCount, unsigned int primitiveType, int p5, int p6,
                                                int p7, GraphicsStructures::VertexElement *elements, int vertexCount,
                                                int unused,
                                                bool alternateType); // 0x00A21F60
    virtual Graphics::Batch *CreateBatch(ECBase::ECDynArray< ::Renderer::VertexStreamEntry> *streams,
                                         unsigned int vertexCount, unsigned int primitiveType, unsigned int firstVertex,
                                         GraphicsStructures::VertexElement *elements,
                                         int unused); // 0x00A21F70
    virtual Graphics::Batch *CreateBatchWithPrimitive(ECBase::ECDynArray< ::Renderer::VertexStreamEntry> *streams,
                                                      int count, int primitive, int, int firstVertex,
                                                      GraphicsStructures::VertexElement *elements,
                                                      int); // 0x00A21F80
    virtual void DestroyBatch(Graphics::Batch *batch);      // 0x00A224C0
    virtual void DrawBatch(Graphics::Batch *batch, int p2, int p3, const D3DDriver::VertexStreamBinding *p4,
                           Graphics::IndexRenderStream *p5); // 0x00A22BF0
    virtual void DrawBatchRange(Graphics::Batch *batch, int p2, int p3, int p4, int p5,
                                const D3DDriver::VertexStreamBinding *p6,
                                Graphics::IndexRenderStream *p7); // 0x00A220C0
    virtual void DrawBatchIndexedRange(Graphics::Batch *batch, int p2, int p3, int p4, int p5, int p6, int p7, int p8,
                                       const D3DDriver::VertexStreamBinding *p9,
                                       Graphics::IndexRenderStream *p10); // 0x00A220D0
    virtual Graphics::RenderFX *CreateEffectFromMemory(const void *data, unsigned int size)
    {
        return 0;
    } // 0x00A21F90 (folded ReturnZero_8)
    virtual Graphics::PixelShader *CreatePixelShaderFromSource(const ECBase::ECString &a, const ECBase::ECString &b,
                                                               const ECBase::ECString &c); // 0x00A21FB0
    virtual Graphics::PixelShader *CreatePixelShaderFromBytecode(void *bytecode);          // 0x00A21FA0
    virtual Graphics::VertexShader *CreateVertexShaderFromSource(const ECBase::ECString &a, const ECBase::ECString &b,
                                                                 const ECBase::ECString &c); // 0x00A21FD0
    virtual Graphics::VertexShader *CreateVertexShaderFromBytecode(void *bytecode);          // 0x00A21FC0
    virtual void DestroyShader(Graphics::Shader *shader);                                    // 0x00A22550
    virtual void SetPixelShader(Graphics::Shader *shader);                                   // 0x00A22F80
    virtual void SetVertexShader(Graphics::Shader *shader);                                  // 0x00A22FF0
    virtual void SetRenderState(int state,
                                unsigned int value); // 0x00A23060
    virtual void SetSamplerStateUnchecked(int sampler, int state,
                                          int value);                // 0x00A220E0
    virtual void SetSamplerState(int sampler, int state, int value); // 0x00A230E0
    virtual Graphics::GraphicsCapabilitiesDriver *GetCapabilities(); // 0x00A22110
    virtual Graphics::Texture2D *CreateTexture2D(int width, int height, int levels, unsigned int usage, int formatIndex,
                                                 int pool); // 0x00A21FE0
    virtual Graphics::TextureCubeMap *CreateTextureCubeMap(unsigned int edge, unsigned int levels, unsigned int flags,
                                                           unsigned int format,
                                                           unsigned int pool); // 0x00A22020
    virtual Graphics::TextureVolume *CreateVolumeTexture(unsigned int width, unsigned int height, unsigned int depth,
                                                         unsigned int levels, unsigned int usage,
                                                         int format); // 0x00A22030
    virtual Graphics::TextureVolume *CreateVolumeTextureFromMemory(unsigned int width, unsigned int height,
                                                                   unsigned int depth, unsigned int mips,
                                                                   unsigned int flags, int formatIndex,
                                                                   const void *data,
                                                                   unsigned int dataSize);     // 0x00A22010
    virtual void SetTextureLoadSize(int width, int height);                                    // 0x00A21FF0
    virtual Graphics::Texture2D *CreateTextureFromMemory(const void *data, unsigned int size); // 0x00A22000
    virtual void DestroyTexture(Graphics::TextureInternal *texture);                           // 0x00A225E0
    virtual void UpdateTexture(Graphics::Texture2D *src, Graphics::Texture2D *dst)
    {
    } // 0x00738C90 (folded NoOp_8)
    virtual void CopyBackBufferToSurface(Graphics::RenderTarget *target, int index); // 0x00A23170
    virtual Graphics::RenderTarget *CreateBackBufferRenderTarget(int index, int);    // 0x00A22120
    virtual Graphics::RenderTarget *CreateTextureRenderTarget(Graphics::TextureInternal *texture, int depthMode,
                                                              int formatIndex); // 0x00A22130
    virtual void DestroyRenderTarget(Graphics::RenderTarget *target);           // 0x00A22670
    virtual void UnbindRenderTarget(unsigned int index);                        // 0x00A23200
    virtual void StretchRect(Graphics::RenderTarget *src, Graphics::RenderTarget *dst, const tagRECT *srcRect,
                             const tagRECT *dstRect, int filter); // 0x00A23270
    virtual GraphicsStructures::FontGlyphBatch *CreateFontGlyphBatch(const ECBase::ECString *name, int height,
                                                                     int width,
                                                                     int flags);   // 0x00A22070
    virtual void DestroyFontGlyphBatch(GraphicsStructures::FontGlyphBatch *batch); // 0x00A22700
    virtual unsigned int PackColor(const float *color);                            // 0x00A22080
    virtual void GetClearColor(float *r, float *g, float *b,
                               float *a);  // 0x00A22090
    virtual IDirect3DDevice9 *GetDevice(); // 0x00A22300
    virtual Graphics::GraphicsDriver *GetWrappedDriver()
    {
        return wrappedDriver;
    } // 0x00A222A0 (folded GetDword_0x4)
    virtual void BindSwapSurface(Graphics::SwapChain *swapChain); // 0x00A23330
    virtual void PresentSurfaceRect(Graphics::SwapChain *swapChain, int left, int right, int top, int bottom,
                                    HWND__ *window);                                                // 0x00A23410
    virtual void PresentSurface(Graphics::SwapChain *swapChain);                                    // 0x00A233A0
    virtual void SetRenderTargetTexture(Graphics::RenderTarget *target, int index, bool a, bool b); // 0x00A234F0
    virtual void ApplyViewport(Graphics::IViewport *viewport);                                      // 0x00A235C0
    virtual int vfunction69(
        Graphics::PixelShader *shader,
        const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &name); // 0x00A22150
    virtual D3DDriver::ShaderParameter *vfunction70(
        Graphics::Shader *shader,
        const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &name); // 0x00A22160
    virtual void SetTexture(Graphics::TextureInternal *texture, int stage);                             // 0x00A23630
    virtual void vfunction72(Graphics::TextureInternal *texture, int sampler);                          // 0x00A22140
    virtual void SetShaderConstants(int startRegister, void *data, int count, bool vertex,
                                    bool isFloat); // 0x00A23AD0 (one jmp to the overload below)
    void SetShaderConstants(int startRegister, const void *data, int count, bool vertex,
                            bool isFloat); // 0x00A23780: writes the command
    virtual void SetShaderParameterBool(Graphics::Shader *shader, D3DDriver::ShaderParameter *parameter,
                                        bool value); // 0x00A239A0
    virtual void SetShaderParameterMatrix(Graphics::Shader *shader, D3DDriver::ShaderParameter *parameter,
                                          const float *data); // 0x00A23980
    virtual void SetShaderParameterVector(Graphics::Shader *shader, D3DDriver::ShaderParameter *parameter,
                                          const float *data); // 0x00A23960
    virtual void SetShaderParameterFloat4(Graphics::Shader *shader, D3DDriver::ShaderParameter *parameter,
                                          float *data); // 0x00A23870
    virtual void SetShaderParameterScalar(Graphics::Shader *shader, D3DDriver::ShaderParameter *parameter,
                                          const float *data); // 0x00A23850
    virtual void SetShaderParameterData(Graphics::Shader *shader, D3DDriver::ShaderParameter *parameter,
                                        const void *data,
                                        unsigned int size); // 0x00A23A40 (one jmp to the overload below)
    void SetShaderParameterData(Graphics::Shader *shader, D3DDriver::ShaderParameter *parameter, const void *data,
                                int size); // 0x00A236C0: writes the signed byte count into the ring
    virtual void SetVertexShaderConstantsFloat(int startRegister, const float *data,
                                               int count); // 0x00A23A50
    virtual void SetVertexShaderConstantsInt(int startRegister, int *data,
                                             int count); // 0x00A23A70
    virtual void SetPixelShaderConstantsFloat(int startRegister, const float *data,
                                              int count); // 0x00A23A90
    virtual void SetPixelShaderConstantsInt(int startRegister, int *data,
                                            int count); // 0x00A23AB0
    virtual void SaveToFile(Graphics::SwapChain *swapChain, const ECBase::ECString &path, int format, int mode,
                            Graphics::Rect rect, ECFileAccess::ImageTextInfo *info, bool asynchronous); // 0x00A23CC0
    virtual void SaveToFileOther(Graphics::RenderTarget *target, const ECBase::ECString &path, int format,
                                 Graphics::Rect rect, ECFileAccess::ImageTextInfo *info); // 0x00A23E20
    virtual void *LockBuffer(Graphics::RenderStream *buffer, unsigned int offset, unsigned int size,
                             unsigned int flags);                // 0x00A22E60
    virtual void UnlockBuffer(Graphics::RenderStream *buffer);   // 0x00A22EA0
    virtual IUmbraRenderer *GetUmbraRenderer();                  // 0x00A222B0
    virtual void DestroyUmbraRenderer(IUmbraRenderer *renderer); // 0x00A222C0
    virtual void LockTexture(Graphics::Texture2D *texture, int level, const tagRECT *rect, Graphics::LockedRect *locked,
                             int unused); // 0x00A22170
    virtual void UploadTextureLevel(Graphics::Texture2D *texture, int level, const tagRECT *rect,
                                    Graphics::LockedRect *source,
                                    unsigned int flags); // 0x00A23AE0
    virtual void SetGammaRamp(const unsigned short *red, const unsigned short *green,
                              const unsigned short *blue); // 0x00A23BF0
    virtual void SetMaxAnisotropy(int value);              // 0x00A221A0
    virtual int GetMaxAnisotropy();                        // 0x00A221C0

    Graphics::GraphicsDriver *wrappedDriver; // +0x04
    GraphicsCommandRing *commandRing;        // +0x08
};
} // namespace Renderer
