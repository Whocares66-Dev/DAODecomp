#pragma once

#include "Graphics/DisplaySettings.h"
#include "Graphics/Rect.h"
#include <xstring>
#include "ECFileAccess/ImageTextInfoFwd.h"
struct IDirect3DTexture9;
struct IDirect3DDevice9;

struct HWND__;
struct tagRECT;
namespace D3DDriver
{
class ShaderParameter;
}
namespace Math
{
class Point4f;
}
namespace GraphicsStructures
{
template <class T> class Array;
class FontGlyphBatch;
class VertexElement;
} // namespace GraphicsStructures
namespace Renderer
{
struct VertexStreamEntry;
class IUmbraRenderer;
} // namespace Renderer
namespace ECBase
{
class ECString;
template <class T> class ECDynArray;
} // namespace ECBase
namespace ECMemory
{
template <class T> class StringAllocator;
}

namespace D3DDriver
{
struct VertexStreamBinding;
}

namespace Graphics
{
class RenderTarget;
class GraphicsCapabilitiesDriver;
class SwapChain;
class IViewport;
class RenderStream;
class VertexRenderStream;
class IndexRenderStream;
class Batch;
class Shader;
class PixelShader;
class VertexShader;
class RenderFX;
class Texture2D;
class TextureCubeMap;
class TextureInternal;
class TextureVolume;
class LockedRect;

// The graphics driver interface: 98 virtual slots, vftable 0x00B2DF1C (many
// slots pure), overridden by D3DDriver::D3DGraphicsDriver (vftable 0x00B2E174,
// 11 more slots) and Renderer::ThreadedGraphicsDriver (vftable 0x00B5834C,
// which forwards most calls to the wrapped driver or into its command ring).
// Slot names are the address library's names for the overrides; the parameter
// counts are the `ret N` of the D3D overrides. Objects the driver creates are
// returned as their abstract classes and handed back as them; raw data (vertex
// and shader bytes, shader constants, locked memory) is `void*`. Slot offsets
// are beside each.
class GraphicsDriver
{
  public:
    virtual ~GraphicsDriver();       // 0x00, 0x00868140
    virtual bool ToggleFullscreen(); // 0x04 (base: ReturnFalse)
    virtual bool SetDisplayMode(int *width, int *height,
                                bool windowed); // 0x08 (base: ReturnFalse_12)
    virtual SwapChain *CreateSwapChain(HWND__ *hwnd, int p2, int p3, bool p4, int p5, bool p6) = 0; // 0x0C
    virtual SwapChain *CreateDefaultSwapChain(bool p) = 0;                                          // 0x10
    virtual void DestroySwapChain(SwapChain *swapChain) = 0;                                        // 0x14
    virtual DisplaySettings GetDisplaySettings() = 0;                                               // 0x18
    virtual HWND__ *GetWindowHandle() = 0;                                                          // 0x1C
    virtual void vfunction8();                                                                      // 0x20 (base: NoOp)
    virtual void vfunction9();                                                                      // 0x24 (base: NoOp)
    virtual bool Present() = 0;                                                                     // 0x28
    virtual void Clear(unsigned int flags) = 0;                                                     // 0x2C
    virtual void SetClearColor(float r, float g, float b, float a) = 0;                             // 0x30
    virtual void SetClearDepth(float depth) = 0;                                                    // 0x34
    virtual void SetClearStencil(unsigned int stencil) = 0;                                         // 0x38
    virtual IViewport *CreateViewport() = 0;                                                        // 0x3C
    virtual void DestroyViewport(IViewport *viewport) = 0;                                          // 0x40
    virtual void SetScissorRect(const tagRECT *rect) = 0;                                           // 0x44
    virtual void BeginScene() = 0;                                                                  // 0x48
    virtual void EndScene() = 0;                                                                    // 0x4C
    virtual bool IsInScene() = 0;                                                                   // 0x50
    virtual VertexRenderStream *CreateVertexStream(const void *data, unsigned int size, unsigned int flags,
                                                   int frequency, bool instanceData, bool indexedData) = 0; // 0x54
    virtual IndexRenderStream *CreateIndexStream(const void *initial, unsigned int size, unsigned int flags,
                                                 unsigned int formatIndex) = 0; // 0x58
    virtual void DestroyStream(RenderStream *stream) = 0;                       // 0x5C
    virtual Batch *CreateIndexedBatch(RenderStream *indexBuffer,
                                      ECBase::ECDynArray<Renderer::VertexStreamEntry> *streams, unsigned int indexCount,
                                      unsigned int primitiveType, int p5, int p6, int p7,
                                      GraphicsStructures::VertexElement *elements, int vertexCount, int unused,
                                      bool alternateType) = 0; // 0x60
    virtual Batch *CreateBatch(ECBase::ECDynArray<Renderer::VertexStreamEntry> *streams, unsigned int vertexCount,
                               unsigned int primitiveType, unsigned int firstVertex,
                               GraphicsStructures::VertexElement *elements,
                               int unused) = 0; // 0x64
    virtual Batch *CreateBatchWithPrimitive(ECBase::ECDynArray<Renderer::VertexStreamEntry> *streams, int count,
                                            int primitive, int, int firstVertex,
                                            GraphicsStructures::VertexElement *elements, int) = 0; // 0x68
    virtual void DestroyBatch(Batch *batch) = 0;                                                   // 0x6C
    virtual void DrawBatch(Batch *batch, int p2, int p3, const D3DDriver::VertexStreamBinding *p4,
                           IndexRenderStream *p5) = 0; // 0x70
    virtual void DrawBatchRange(Batch *batch, int p2, int p3, int p4, int p5, const D3DDriver::VertexStreamBinding *p6,
                                IndexRenderStream *p7) = 0; // 0x74
    virtual void DrawBatchIndexedRange(Batch *batch, int p2, int p3, int p4, int p5, int p6, int p7, int p8,
                                       const D3DDriver::VertexStreamBinding *p9,
                                       IndexRenderStream *p10) = 0; // 0x78
    virtual RenderFX *CreateEffectFromMemory(const void *data,
                                             unsigned int size) = 0; // 0x7C
    virtual PixelShader *CreatePixelShaderFromSource(const ECBase::ECString &a, const ECBase::ECString &b,
                                                     const ECBase::ECString &c) = 0; // 0x80
    virtual PixelShader *CreatePixelShaderFromBytecode(void *bytecode) = 0;          // 0x84
    virtual VertexShader *CreateVertexShaderFromSource(const ECBase::ECString &a, const ECBase::ECString &b,
                                                       const ECBase::ECString &c) = 0; // 0x88
    virtual VertexShader *CreateVertexShaderFromBytecode(void *bytecode) = 0;          // 0x8C
    virtual void DestroyShader(Shader *shader) = 0;                                    // 0x90
    virtual void SetPixelShader(Shader *shader) = 0;                                   // 0x94
    virtual void SetVertexShader(Shader *shader) = 0;                                  // 0x98
    virtual void SetRenderState(int state,
                                unsigned int value) = 0; // 0x9C
    virtual void SetSamplerStateUnchecked(int sampler, int state,
                                          int value) = 0;                // 0xA0
    virtual void SetSamplerState(int sampler, int state, int value) = 0; // 0xA4
    virtual GraphicsCapabilitiesDriver *GetCapabilities() = 0;           // 0xA8
    virtual Texture2D *CreateTexture2D(int width, int height, int levels, unsigned int usage, int formatIndex,
                                       int pool) = 0; // 0xAC
    virtual TextureCubeMap *CreateTextureCubeMap(unsigned int edge, unsigned int levels, unsigned int flags,
                                                 unsigned int format,
                                                 unsigned int pool) = 0; // 0xB0
    virtual TextureVolume *CreateVolumeTexture(unsigned int width, unsigned int height, unsigned int depth,
                                               unsigned int levels, unsigned int usage, int format) = 0; // 0xB4
    virtual TextureVolume *CreateVolumeTextureFromMemory(unsigned int width, unsigned int height, unsigned int depth,
                                                         unsigned int mips, unsigned int flags, int formatIndex,
                                                         const void *data,
                                                         unsigned int dataSize) = 0; // 0xB8
    virtual void SetTextureLoadSize(int width, int height) = 0;                      // 0xBC
    virtual Texture2D *CreateTextureFromMemory(const void *data,
                                               unsigned int size) = 0;         // 0xC0
    virtual void DestroyTexture(TextureInternal *texture) = 0;                 // 0xC4
    virtual void UpdateTexture(Texture2D *src, Texture2D *dst) = 0;            // 0xC8
    virtual void CopyBackBufferToSurface(RenderTarget *target, int index) = 0; // 0xCC
    virtual RenderTarget *CreateBackBufferRenderTarget(int index,
                                                       int) = 0; // 0xD0
    virtual RenderTarget *CreateTextureRenderTarget(TextureInternal *texture, int depthMode,
                                                    int formatIndex) = 0; // 0xD4
    virtual void DestroyRenderTarget(RenderTarget *target) = 0;           // 0xD8
    virtual void UnbindRenderTarget(unsigned int index) = 0;              // 0xDC
    virtual void StretchRect(RenderTarget *src, RenderTarget *dst, const tagRECT *srcRect, const tagRECT *dstRect,
                             int filter) = 0; // 0xE0
    virtual GraphicsStructures::FontGlyphBatch *CreateFontGlyphBatch(const ECBase::ECString *name, int height,
                                                                     int width,
                                                                     int flags);   // 0xE4 (0x0053A970)
    virtual void DestroyFontGlyphBatch(GraphicsStructures::FontGlyphBatch *batch); // 0xE8 (0x0053AC50)
    virtual unsigned int PackColor(const float *color) = 0;                        // 0xEC
    virtual void GetClearColor(float *r, float *g, float *b,
                               float *a); // 0xF0 (0x0041D430)
    virtual bool LoadMeshFromXFile(const ECBase::ECString *filename,
                                   GraphicsStructures::Array<Math::Point4f> *positions,
                                   GraphicsStructures::Array<Math::Point4f> *normals,
                                   GraphicsStructures::Array<Math::Point4f> *tangents,
                                   GraphicsStructures::Array<Math::Point4f> *binormals,
                                   GraphicsStructures::Array<GraphicsStructures::Array<Math::Point4f> > *textures,
                                   ECBase::ECDynArray<unsigned int> *indices) // 0x00868150 (slot 0xF4)
    {
        return false;
    }
    virtual IDirect3DDevice9 *GetDevice();              // 0xF8 (base: ReturnZero)
    virtual GraphicsDriver *GetWrappedDriver();         // 0xFC
    virtual void BindSwapSurface(SwapChain *swapChain); // 0x100 (0x0053A7A0)
    virtual void PresentSurfaceRect(SwapChain *swapChain, int left, int right, int top, int bottom,
                                    HWND__ *window);   // 0x104 (0x0053A7E0)
    virtual void PresentSurface(SwapChain *swapChain); // 0x108 (0x0053A7B0)
    virtual void SetRenderTargetTexture(RenderTarget *target, int index, bool a,
                                        bool b);     // 0x10C (0x0053AA80)
    virtual void ApplyViewport(IViewport *viewport); // 0x110 (0x0053A820)
    // 0x114 and 0x118 look a parameter of a device shader up by its narrow name
    // (the pool char string, ECBase::PoolCharString: BinkVideo::CreateDrawResources
    // 0x004D7540 builds it through its assign 0x004C1750) and return what the
    // shader returns: 0x114 forwards to the shader's slot 10, 0x118 to its slot 2
    // (0x004D7540 keeps the results as sampler and constant handles).
    // ThreadedGraphicsDriver forwards both to the wrapped driver unqueued
    // (0x00A22150, 0x00A22160), unlike its texture setters.
    virtual int vfunction69(PixelShader *shader,
                            const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> >
                                &name); // 0x114 (0x0053A830)
    virtual D3DDriver::ShaderParameter *vfunction70(
        Shader *shader, const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> >
                            &name);                               // 0x118 (0x0053A870, one body with slot 72)
    virtual void SetTexture(TextureInternal *texture, int stage); // 0x11C (0x0053A850)
    virtual void vfunction72(TextureInternal *texture,
                             int sampler); // 0x120 (folded with slot 70)
    virtual void SetShaderConstants(int startRegister, void *data, int count, bool vertex, bool isFloat) = 0; // 0x124
    virtual void SetShaderParameterBool(Shader *shader, D3DDriver::ShaderParameter *parameter,
                                        bool value); // 0x128 (0x0053A910)
    virtual void SetShaderParameterMatrix(Shader *shader, D3DDriver::ShaderParameter *parameter,
                                          const float *data); // 0x12C (0x0053A8F0)
    virtual void SetShaderParameterVector(Shader *shader, D3DDriver::ShaderParameter *parameter,
                                          const float *data); // 0x130 (0x0053A8D0)
    virtual void SetShaderParameterFloat4(Shader *shader, D3DDriver::ShaderParameter *parameter,
                                          float *data); // 0x134 (0x0053A8B0)
    virtual void SetShaderParameterScalar(Shader *shader, D3DDriver::ShaderParameter *parameter,
                                          const float *data); // 0x138 (0x0053A890)
    virtual void SetShaderParameterData(Shader *shader, D3DDriver::ShaderParameter *parameter, const void *data,
                                        unsigned int size); // 0x13C (0x0053A930)
    virtual void SetVertexShaderConstantsFloat(int startRegister, const float *data,
                                               int count) = 0; // 0x140
    virtual void SetVertexShaderConstantsInt(int startRegister, int *data,
                                             int count) = 0; // 0x144
    virtual void SetPixelShaderConstantsFloat(int startRegister, const float *data,
                                              int count) = 0; // 0x148
    virtual void SetPixelShaderConstantsInt(int startRegister, int *data,
                                            int count) = 0; // 0x14C
    virtual void SaveToFile(SwapChain *swapChain, const ECBase::ECString &path, int format, int mode, Rect rect,
                            ECFileAccess::ImageTextInfo *info, bool asynchronous); // 0x150 (0x0053AC70)
    virtual void SaveToFileOther(RenderTarget *target, const ECBase::ECString &path, int format, Rect rect,
                                 ECFileAccess::ImageTextInfo *info); // 0x154 (0x0053ACD0)
    virtual void *LockBuffer(RenderStream *buffer, unsigned int offset, unsigned int size,
                             unsigned int flags);                          // 0x158 (0x0053AA00)
    virtual void UnlockBuffer(RenderStream *buffer);                       // 0x15C (0x0053AA50)
    virtual bool ResetDevice();                                            // 0x160 (base: ReturnTrue)
    virtual Renderer::IUmbraRenderer *GetUmbraRenderer();                  // 0x164 (base: ReturnZero)
    virtual void DestroyUmbraRenderer(Renderer::IUmbraRenderer *renderer); // 0x168 (base: NoOp_4)
    virtual void LockTexture(Texture2D *texture, int level, const tagRECT *rect, LockedRect *locked,
                             int unused); // 0x16C (0x0053A950)
    virtual void UploadTextureLevel(Texture2D *texture, int level, const tagRECT *rect, LockedRect *source,
                                    unsigned int flags); // 0x170 (0x0053AAB0)
    virtual void SetGammaRamp(const unsigned short *red, const unsigned short *green,
                              const unsigned short *blue); // 0x174 (base: NoOp_12)
    virtual void SetMaxAnisotropy(int value);              // 0x178 (base: NoOp_4)
    virtual int GetMaxAnisotropy();                        // 0x17C (base: ReturnOne)
    virtual void FlushUmbraLines();                        // 0x180 (base: NoOp)
    virtual float GetAspectCorrection();                   // 0x184

    void ApplyBrightnessContrastGamma(float brightness, float contrast,
                                      float gamma); // 0x0053AB10 (ret 0xC)
};

inline GraphicsDriver::~GraphicsDriver()
{
}

GraphicsDriver *GetDirectDriver();  // 0x005278B0
GraphicsDriver *GetCurrentDriver(); // 0x005278C0
GraphicsDriver *GetSubmitDriver();  // the driver the submit side draws through
} // namespace Graphics
