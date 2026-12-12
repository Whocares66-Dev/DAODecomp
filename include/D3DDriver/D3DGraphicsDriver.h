#pragma once
// D3DDriver::D3DGraphicsDriver: the Direct3D 9 implementation of
// Graphics::GraphicsDriver. vftable 0x00B2E174 (109 slots: the base's 98 and 11
// of its own, 98..108), constructor 0x0086BA80, deleting destructor 0x0086B540.
// The state cache at +0x1AC is the 0x71AC-byte D3DStateCache. The members are
// named from the proven fields of the matched methods (offsets in the
// comments).
#include "Multithreading/Mutex.h" // first: it orders intrin.h before windows.h
#include <windows.h>
#include <d3d9.h>
#include "Graphics/GraphicsDriver.h"
#include "ECBase/ECDynArray.h"
#include "D3DDriver/D3DStateCache.h"
#include "D3DDriver/D3DDeviceStateCache.h"
#include "D3DDriver/CreationParameters.h"
namespace Graphics { class TextureInternal; }
struct IDirect3DTexture9;

namespace D3DDriver
{
class D3DResetable;
class D3DGraphicsDriverManager;
class D3DGraphicsCapabilitiesDriver;
class D3DUmbraRenderer;

class D3DGraphicsDriver : public Graphics::GraphicsDriver
{
  public:
    D3DGraphicsDriver(const CreationParameters *params, bool windowed, D3DGraphicsDriverManager *mgr,
                      HWND hwnd); // 0x0086BA80
    virtual ~D3DGraphicsDriver(); // 0x0086B540 (deleting)

    virtual bool ToggleFullscreen(); // 0x00869A90
    virtual bool SetDisplayMode(int *width, int *height,
                                bool windowed); // 0x0086ADF0
    virtual Graphics::SwapChain *CreateSwapChain(HWND__ *hwnd, int p2, int p3, bool p4, int p5,
                                                 bool p6);          // 0x00869F30
    virtual Graphics::SwapChain *CreateDefaultSwapChain(bool p);    // 0x0086A0C0
    virtual void DestroySwapChain(Graphics::SwapChain *swapChain);  // 0x00869960 (folded DeleteObject)
    virtual DisplaySettings GetDisplaySettings();                   // 0x00868420
    virtual HWND__ *GetWindowHandle();                              // 0x0086B4D0 (folded GetDword_0x168)
    virtual bool Present();                                         // 0x00868400
    virtual void Clear(unsigned int flags);                         // 0x008685F0
    virtual void SetClearColor(float r, float g, float b, float a); // 0x00868490
    virtual void SetClearDepth(float depth);                        // 0x008685B0
    virtual void SetClearStencil(unsigned int stencil);             // 0x008685C0
    virtual Graphics::IViewport *CreateViewport();                  // 0x008686C0
    virtual void DestroyViewport(Graphics::IViewport *viewport);    // 0x00869960 (folded DeleteObject)
    virtual void SetScissorRect(const tagRECT *rect);               // 0x008685D0
    virtual void BeginScene();                                      // 0x00868730
    virtual void EndScene();                                        // 0x00868760
    virtual bool IsInScene();                                       // 0x008687A0
    virtual Graphics::VertexRenderStream *CreateVertexStream(const void *data, unsigned int size, unsigned int flags,
                                                             int frequency, bool instanceData,
                                                             bool indexedData); // 0x008687B0
    virtual Graphics::IndexRenderStream *CreateIndexStream(const void *initial, unsigned int size, unsigned int flags,
                                                           unsigned int formatIndex); // 0x0086A3F0
    virtual void DestroyStream(Graphics::RenderStream *stream);                       // 0x008688C0
    virtual Graphics::Batch *CreateIndexedBatch(Graphics::RenderStream *indexBuffer,
                                                ECBase::ECDynArray<Renderer::VertexStreamEntry> *streams,
                                                unsigned int indexCount, unsigned int primitiveType, int p5, int p6,
                                                int p7, GraphicsStructures::VertexElement *elements, int vertexCount,
                                                int unused,
                                                bool alternateType); // 0x0086AB90
    virtual Graphics::Batch *CreateBatch(ECBase::ECDynArray<Renderer::VertexStreamEntry> *streams,
                                         unsigned int vertexCount, unsigned int primitiveType,
                                         unsigned int firstVertex, GraphicsStructures::VertexElement *elements,
                                         int unused); // 0x0086A710
    virtual Graphics::Batch *CreateBatchWithPrimitive(ECBase::ECDynArray<Renderer::VertexStreamEntry> *streams,
                                                      int count, int primitive, int a4, int firstVertex,
                                                      GraphicsStructures::VertexElement *elements,
                                                      int a7); // 0x0086A950
    virtual void DestroyBatch(Graphics::Batch *batch);         // 0x00869960 (folded DeleteObject)
    virtual void DrawBatch(Graphics::Batch *batch, int instances, int offset,
                           const D3DDriver::VertexStreamBinding *single,
                           Graphics::IndexRenderStream *indexStreamOverride); // 0x008688E0
    virtual void DrawBatchRange(Graphics::Batch *batch, int startVertex, int primitiveCount, int instances, int offset,
                                const D3DDriver::VertexStreamBinding *single,
                                Graphics::IndexRenderStream *indexStreamOverride); // 0x008689A0
    virtual void DrawBatchIndexedRange(Graphics::Batch *batch, int baseVertexIndex, int minVertexIndex, int numVertices,
                                       int startIndex, int primitiveCount, int instances, int offset,
                                       const D3DDriver::VertexStreamBinding *single,
                                       Graphics::IndexRenderStream *indexStreamOverride);    // 0x008689E0
    virtual Graphics::RenderFX *CreateEffectFromMemory(const void *data, unsigned int size); // 0x00868B40
    virtual Graphics::PixelShader *CreatePixelShaderFromSource(const ECBase::ECString &a, const ECBase::ECString &b,
                                                               const ECBase::ECString &c); // 0x00868AB0
    virtual Graphics::PixelShader *CreatePixelShaderFromBytecode(void *bytecode);          // 0x00868A20
    virtual Graphics::VertexShader *CreateVertexShaderFromSource(const ECBase::ECString &a, const ECBase::ECString &b,
                                                                 const ECBase::ECString &c); // 0x00868C60
    virtual Graphics::VertexShader *CreateVertexShaderFromBytecode(void *bytecode);          // 0x00868BD0
    virtual void DestroyShader(Graphics::Shader *shader);                                                // 0x00868D30
    virtual void SetPixelShader(Graphics::Shader *shader);                                               // 0x00868CF0
    virtual void SetVertexShader(Graphics::Shader *shader);                                              // 0x00868D10
    virtual void SetRenderState(int state,
                                unsigned int value); // 0x00868E90
    virtual void SetSamplerStateUnchecked(int sampler, int state,
                                          int value);                // 0x00868F60
    virtual void SetSamplerState(int sampler, int state, int value); // 0x00868F10
    virtual Graphics::GraphicsCapabilitiesDriver *GetCapabilities(); // 0x0081B2C0 (folded GetDword_0xFC)
    virtual Graphics::Texture2D *CreateTexture2D(int width, int height, int levels, unsigned int usage, int formatIndex,
                                                 int pool); // 0x00868FB0
    virtual Graphics::TextureCubeMap *CreateTextureCubeMap(unsigned int edge, unsigned int levels, unsigned int flags,
                                                           unsigned int format,
                                                           unsigned int pool); // 0x008693C0
    virtual Graphics::TextureVolume *CreateVolumeTexture(unsigned int width, unsigned int height, unsigned int depth,
                                                         unsigned int levels, unsigned int usage,
                                                         int format); // 0x008694D0
    virtual Graphics::TextureVolume *CreateVolumeTextureFromMemory(unsigned int width, unsigned int height,
                                                                   unsigned int depth, unsigned int mips,
                                                                   unsigned int flags, int formatIndex,
                                                                   const void *data,
                                                                   unsigned int dataSize);     // 0x008690F0
    virtual void SetTextureLoadSize(int width, int height);                                    // 0x0086B4E0
    virtual Graphics::Texture2D *CreateTextureFromMemory(const void *data, unsigned int size); // 0x00869200
    virtual void DestroyTexture(Graphics::TextureInternal *texture);                                                // 0x008695D0
    virtual void UpdateTexture(Graphics::Texture2D *src, Graphics::Texture2D *dst);            // 0x008698C0
    virtual void CopyBackBufferToSurface(Graphics::RenderTarget *target, int index);           // 0x00869900
    virtual Graphics::RenderTarget *CreateBackBufferRenderTarget(int index, int a2);           // 0x00869610
    virtual Graphics::RenderTarget *CreateTextureRenderTarget(Graphics::TextureInternal *texture, int depthMode,
                                                              int formatIndex); // 0x008696E0
    virtual void DestroyRenderTarget(Graphics::RenderTarget *target);           // 0x00869960 (folded DeleteObject)
    virtual void UnbindRenderTarget(unsigned int index);                        // 0x00869980
    virtual void StretchRect(Graphics::RenderTarget *src, Graphics::RenderTarget *dst, const tagRECT *srcRect,
                             const tagRECT *dstRect, int filter);               // 0x00869840
    virtual unsigned int PackColor(const float *color); // 0x008699F0
    virtual void GetClearColor(float *r, float *g, float *b,
                               float *a); // 0x00868550
    virtual bool LoadMeshFromXFile(const ECBase::ECString *filename, GraphicsStructures::Array<Math::Point4f> *positions,
                                   GraphicsStructures::Array<Math::Point4f> *normals,
                                   GraphicsStructures::Array<Math::Point4f> *tangents,
                                   GraphicsStructures::Array<Math::Point4f> *binormals,
                                   GraphicsStructures::Array<GraphicsStructures::Array<Math::Point4f> > *textures,
                                   ECBase::ECDynArray<unsigned int> *indices); // 0x0086B610 (LoadMeshFromXFile)
    virtual IDirect3DDevice9 *GetDevice();                                     // 0x0086B500
    virtual void SetTexture(Graphics::TextureInternal *texture, int stage); // 0x00869890
    virtual void SetShaderConstants(int startRegister, void *data, int count, bool vertex, bool isFloat); // 0x00868E10
    virtual void SetVertexShaderConstantsFloat(int startRegister, const float *data,
                                               int count); // 0x00868D50
    virtual void SetVertexShaderConstantsInt(int startRegister, int *data,
                                             int count); // 0x00868D80
    virtual void SetPixelShaderConstantsFloat(int startRegister, const float *data,
                                              int count); // 0x00868DB0
    virtual void SetPixelShaderConstantsInt(int startRegister, int *data,
                                            int count); // 0x00868DE0
    virtual bool ResetDevice();                         // 0x0086B030
    virtual Renderer::IUmbraRenderer *GetUmbraRenderer();                  // 0x00869CC0
    virtual void DestroyUmbraRenderer(Renderer::IUmbraRenderer *renderer); // 0x00869D40
    virtual void SetGammaRamp(const unsigned short *red, const unsigned short *green,
                              const unsigned short *blue); // 0x00869C30
    virtual void SetMaxAnisotropy(int value);   // 0x0086B510
    virtual int GetMaxAnisotropy();             // 0x0086B520
    virtual void FlushUmbraLines();             // 0x00869D70
    virtual float GetAspectCorrection();        // 0x0086B530

    // slots 98..108, the D3D driver's own
    virtual void SetDevice(IDirect3DDevice9 *dev); // 0x00868390
    virtual void SetResetFailed(bool failed);      // 0x0086B4B0
    virtual bool GetResetFailed()
    {
        return resetFailed;
    } // 0x0086B4C0 (folded GetByte_0x16C)
    virtual bool HasDisplaySettingsChanged(const CreationParameters *settings); // 0x00869A60
    virtual bool SetDisplaySettings(const CreationParameters *settings);        // 0x00869B90
    virtual void ReleaseResetables(bool unused);                                // 0x0086AF30
    virtual void RestoreResetables();                                           // 0x0086AFB0
    virtual void ApplyWindowStyle();                                            // 0x00869BD0
    virtual int OnDeviceReset(IDirect3DDevice9 *unused)
    {
        return 0;
    } // (folded ReturnZero_4)
    virtual void RegisterResetable(D3DResetable *resetable);   // 0x0086BC90
    virtual void UnregisterResetable(D3DResetable *resetable); // 0x0086B330

    void ClearStateValueTables() throw(); // 0x008681B0
    void InitStateValueTables() throw();  // 0x00868210
    void QueryTextureFilterSupport();     // 0x0086B560
    void UpdateAspectCorrection();        // 0x0086A500

    // tables in the exe's data (the render/sampler state and format conversions)
    static const D3DPOOL s_poolToD3D[4];
    static const D3DFORMAT s_formatToD3D[42];
    static const unsigned int s_formatElementSize[41];
    static const D3DSAMPLERSTATETYPE s_samplerStateToD3D[12];
    static const D3DPRIMITIVETYPE s_primitiveTypeToD3D[6];

    int renderStateValueTable[0x33];           // +0x04
    int samplerStateValueTable[11];            // +0xD0
    D3DGraphicsCapabilitiesDriver *capsDriver; // +0xFC
    IDirect3DDevice9 *device;                  // +0x100
    union {
        unsigned int clearColor; // +0x104
        struct
        {
            unsigned char clearBlue;
            unsigned char clearGreen;
            unsigned char clearRed;
            unsigned char clearAlpha;
        };
    };
    unsigned int clearStencil; // +0x108
    int maxAnisotropy;         // +0x10C
    float clearDepth;          // +0x110
    int pad114[(0x12c - 0x114) / 4];
    CreationParameters *parameterCopy;             // +0x12C
    bool windowed;                                 // +0x130
    RECT windowedRect;                             // +0x134
    RECT fullscreenRect;                           // +0x144
    RECT initialWindowRect;                        // +0x154
    D3DGraphicsDriverManager *manager;             // +0x164
    HWND hwnd;                                     // +0x168
    bool resetFailed;                              // +0x16C
    unsigned int windowStyle;                      // +0x170
    ECBase::ECDynArray<D3DResetable *> resetables; // +0x174
    Multithreading::Mutex resetablesMutex;         // +0x184
    unsigned int unsupportedFilterFlags;           // +0x1A4
    volatile unsigned int unsupportedFilterFlags2; // +0x1A8
    D3DDeviceStateCache stateCache;                // +0x1AC
    bool inScene;                                  // +0x735C
    int textureLoadWidth;                          // +0x7360
    int textureLoadHeight;                         // +0x7364
    float aspectCorrection;                        // +0x7368
    D3DUmbraRenderer *umbraRenderer;               // +0x736C
};
} // namespace D3DDriver
