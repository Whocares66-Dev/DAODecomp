#pragma once
// Renderer::ScaleformRenderer, read from the exe (the game's GRenderer
// implementation over Direct3D 9). Size 0x408: the creator at 0x00529F1E
// allocates `push 0x408; call 0x00419220` (the Scaleform allocator) and runs
// the constructor 0x00A21D20 on it. Bases (RTTI): GRefCountBaseImpl, GRenderer,
// then this class; one vftable 0x00B58254 of 33 slots. Slots 4, 12, 13 and 31,
// 32 are the base class's default bodies (Stub::NoOp / ReturnFalse); slot 30
// (ReleaseResources) is an empty override (Stub::NoOp 0x005BDCF0).
#include "gfx/GRenderer.h"
#include "gfx/GAtomic.h"
#include "gfx/GMatrix2D.h"
#include "gfx/GTLTypes.h"
#include "GRendererNode.h"
#include "Renderer/GDynamicVertexStream.h"
#include "Multithreading/SynchSafePointer.h"
#include <stddef.h>
namespace D3DDriver { class D3DViewport; }

namespace Graphics
{
class GraphicsDriver;
class MaterialShader;
class Shader;
} // namespace Graphics

namespace D3DDriver
{
class ShaderParameter;
}
namespace Renderer
{
class ScaleformRenderer : public GRenderer
{
  public:
    // Common shader slot fields (the constructor's two __ehvec_ctor calls use
    // strides 0x1C and 0x20 with the element constructor 0x00A217F0, which builds
    // a SynchSafePointer from null, and the destructor 0x00A216B0 releases it).
    class ShaderRecord
    {
      public:
        inline ShaderRecord();                                             // 0x00A217F0
        inline ~ShaderRecord();                                            // 0x00A216B0
        Multithreading::SynchSafePointer<Graphics::MaterialShader> handle; // +0x00
        Graphics::Shader *shader;                                          // +0x08
        D3DDriver::ShaderParameter *primaryParam;                                                  // +0x0C ("mvp" for VS, "cmul" for PS)
    };

    struct PixelShaderRecord : public ShaderRecord
    {
        D3DDriver::ShaderParameter *colorAddParam; // +0x10 ("cadd")
        D3DDriver::ShaderParameter *texture0;      // +0x14
        D3DDriver::ShaderParameter *texture1;      // +0x18
    };

    struct VertexShaderRecord : public ShaderRecord
    {
        D3DDriver::ShaderParameter *texgenX[2]; // +0x10: LoadShaders binds texgenx0 and texgenx1
        D3DDriver::ShaderParameter *texgenY[2]; // +0x18: LoadShaders binds texgeny0 and texgeny1
    };

    // A fill style, 0x78 bytes (the constructor's loop `add ebp,0x78` over two of
    // them, from 0x00A21E22). fillStyles[0] is the fill style (FillStyleDisable
    // 0x00A204B0 `add ecx,0x30c`), fillStyles[1] the line style (LineStyleDisable
    // 0x00A204C0 `add ecx,0x384`).
    class FillStyle
    {
      public:
        FillStyle();                             // 0x00A20600
        void Disable();                          // 0x00A1FFC0
        void SetCxform(const Cxform *cxform);    // 0x00A1FFD0 (ret 4): rep movsd of 8
                                                 // dwords to +0xC; callers pass the
                                                 // renderer's cxform (+0x20C)
        void SetColor(GColor color);             // 0x00A20630 (ret 4): LineStyleColor
                                                 // 0x00A207A0 builds Cxform::Transform's GColor
                                                 // return in this argument's slot
        void Apply(ScaleformRenderer *renderer); // 0x00A20B30 (ret 4): calls ApplyBlendMode,
                                                 // SetPixelShader, ApplyColor on the argument
        void SetBitmap(const FillTexture *fill,
                       const Cxform *cxform); // 0x00A20C20 (ret 8): copies 9 dwords of
                                              // FillStyleBitmap's FillTexture to +0x30
        void SetGouraud(GouraudFillType type, const FillTexture *tex0, const FillTexture *tex1, const FillTexture *tex2,
                        const Cxform *cxform); // 0x00A20C80 (ret 0x14):
                                               // FillStyleGouraud's arguments
        int mode;                              // +0x00: Disable 0, SetColor 1, SetBitmap 2, SetGouraud 3
        GouraudFillType gouraudType;           // +0x04: SetGouraud's first argument
        GColor color;                          // +0x08: SetColor's argument; SetBitmap stores 0xFFFFFFFF;
                                               // Apply tests the byte at +0xB with 0xFF
        Cxform cxform;                         // +0x0C: constructor 0x00A20600 calls
                                               // GRenderer::Cxform::Cxform 0x009791D0 on it
        bool hasCxformAdd;                     // +0x2C: SetCxform sets it 0/1 from the floats at +0x10,
                                               // +0x18, +0x20, +0x28 compared with 1.0
        FillTexture texture;                   // +0x30: SetBitmap's copy; GMatrix2D::SetIdentity
                                               // 0x009779B0 on +0x34 in the constructor; Disable
                                               // clears +0x30; Apply passes +0x50 to ApplySampleMode
                                               // and +0x30 to ApplyFillTexture
        FillTexture texture2;                  // +0x54: SetGouraud copies tex1 here; SetIdentity on
                                               // +0x58 in the constructor
    };

    ScaleformRenderer();                          // 0x00A21D20
    virtual ~ScaleformRenderer();                 // slot 0, scalar deleting destructor
                                                  // 0x00A217D0, body 0x00A216C0
    virtual bool GetRenderCaps(RenderCaps *caps); // slot 1, 0x00A1FBA0 (ret 4)
    virtual GTexture *CreateTexture();            // slot 2, 0x00A202B0: a new GTextureD3D9Impl
    virtual void BeginFrame();                    // slot 3, 0x00A1FA00
    virtual void BeginDisplay(GColor backgroundColor, const GViewport &viewport, Float x0, Float x1, Float y0,
                              Float y1);         // slot 5, 0x00A20F10
    virtual void EndDisplay();                   // slot 6, 0x00A1FBD0
    virtual void SetMatrix(const Matrix &m);     // slot 7, 0x00A20340
    virtual void SetUserMatrix(const Matrix &m); // slot 8, 0x00A20380
    virtual void SetCxform(const Cxform &cx);    // slot 9, 0x00A1FC00
    virtual void PushBlendMode(BlendType mode);  // slot 10, 0x00A215E0
    virtual void PopBlendMode();                 // slot 11, 0x00A21630
    virtual void SetVertexData(const void *vertices, int count, VertexFormat format,
                               CacheProvider *cache = 0); // slot 14, 0x00A207D0
    virtual void SetIndexData(const void *indices, int count, IndexFormat format,
                              CacheProvider *cache = 0); // slot 15, 0x00A208E0
    virtual void ReleaseCachedData(CachedData *data,
                                   CachedDataType type); // slot 16, 0x00A204D0
    virtual void DrawIndexedTriList(int baseVertexIndex, int minVertexIndex, int numVertices, int startIndex,
                                    int triangleCount); // slot 17, 0x00A20D70
    virtual void DrawLineStrip(int baseVertexIndex,
                               int lineCount);             // slot 18, 0x00A20E80
    virtual void LineStyleDisable();                       // slot 19, 0x00A204C0
    virtual void LineStyleColor(GColor color);             // slot 20, 0x00A207A0
    virtual void FillStyleDisable();                       // slot 21, 0x00A204B0
    virtual void FillStyleColor(GColor color);             // slot 22, 0x00A20770
    virtual void FillStyleBitmap(const FillTexture *fill); // slot 23, 0x00A20D20 (ret 4)
    virtual void FillStyleGouraud(GouraudFillType type, const FillTexture *tex0 = 0, const FillTexture *tex1 = 0,
                                  const FillTexture *tex2 = 0); // slot 24, 0x00A20D40
    virtual void DrawBitmaps(BitmapDesc *bitmaps, int listSize, int startIndex, int count, const GTexture *texture,
                             const Matrix &m,
                             CacheProvider *cache = 0);             // slot 25, 0x00A209A0
    virtual void BeginSubmitMask(SubmitMaskMode mode = Mask_Clear); // slot 26, 0x00A1FD70
    virtual void EndSubmitMask();                                   // slot 27, 0x00A1FF10
    virtual void DisableMask();                                     // slot 28, 0x00A1FF80
    virtual void GetRenderStats(Stats *stats,
                                bool reset = false); // slot 29, 0x00A205B0
    virtual void ReleaseResources();                 // slot 30, Stub::NoOp 0x005BDCF0

    // non-virtual helpers (the library's names; parameter types INFERRED from the
    // callers' pushes and the ret counts)
    void SetPixelShader(int index);            // 0x00A1FA50 (ret 4)
    void SetVertexShader(int index);           // 0x00A1FA90 (ret 4)
    void ApplyBlendMode(int mode);             // 0x00A1FC20 (ret 4)
    void ApplySampleMode(int stage, int mode); // 0x00A1FD20 (ret 8)
    void ApplyFillTexture(const FillTexture *fill,
                          int stage);       // 0x00A20020 (FillStyle::Apply passes its
                                            // FillTexture at +0x30)
    void ApplyCxform(const Cxform *cxform); // 0x00A20200 (ret 4; FillStyle::Apply
                                            // passes its Cxform at +0xC)
    void ApplyColor(GColor color);          // 0x00A203C0 (ret 4; FillStyle::Apply 0x00A20B83
                                            // copy-constructs the GColor in the argument slot)
    void ApplyMatrix(const GMatrix2D *matrix);         // 0x00A20680 (ret 4)
    void RefreshTextureHandles();           // 0x00A20550
    void ReleaseShaders();                  // 0x00A21800
    bool LoadShaders();                     // 0x00A21860
    void OnDeviceLost();                    // 0x00A21850: ReleaseShaders
    bool OnDeviceReset();                   // 0x00A21F00: LoadShaders

    GLock lock;                                           // +0x10 (constructor 0x0041A8E0 with 0), 0x14 bytes
    unsigned char useFixedViewport;                       // +0x24
    int fixedViewportLeft;                                // +0x28
    int fixedViewportTop;                                 // +0x2C
    int width;                                            // +0x30 (0x400 in the constructor)
    int height;                                           // +0x34 (0x300)
    Graphics::GraphicsDriver *driver;                     // +0x38 (constructor 0x00A21E53:
                                                          // D3DGraphicsDriverManager::Get()'s slot 7 GetCurrentDriver;
                                                          // FillStyle::Apply calls its slot 39 SetRenderState)
    int unk3C;                                            // +0x3C
    PixelShaderRecord vertexShaders[7];                   // +0x40 (7 * 0x1C)
    int currentPixelShader;                               // +0x104
    VertexShaderRecord shaderSlotsB[5];                   // +0x108 (5 * 0x20)
    int currentShader;                                    // +0x1A8 (-1)
    int deviceViewport;                                   // +0x1AC (the driver's slot 15 result)
    unsigned char unk1B0, unk1B1, unk1B2, unk1B3;         // +0x1B0..+0x1B3
    int stencilRef;                                       // +0x1B4
    int maxStencilRef;                                    // +0x1B8
    float frameRectWidth;                                 // +0x1BC: fabs(x1 - x0), stored by BeginDisplay 0x00A20F8F
    float frameRectHeight;                                // +0x1C0: fabs(y1 - y0), stored by BeginDisplay 0x00A20FAF
    GMatrix2D userMatrix;                                 // +0x1C4 (SetIdentity), 0x18 bytes
    GMatrix2D matrix;                                     // +0x1DC
    GMatrix2D matrix2;                                    // +0x1F4
    Cxform cxform;                                        // +0x20C (GRenderer::Cxform::Cxform 0x009791D0), 0x20 bytes
    int statTriangles, statLines, statPrimitives, statMasks; // +0x22C..+0x238 (zeroed)
    GDynamicVertexStream stream;                          // +0x23C, 0xB4 bytes (constructor 0x00A26520,
                                                          // Initialize 0x00A270E0)
    int sampleModeStage0;                                 // +0x2F0
    int sampleModeStage1;                                 // +0x2F4
    int blendMode;                                        // +0x2F8: current blend mode
    GTL::garray<int> blendStack;                          // +0x2FC
    char pad_0308[4];                                     // +0x308
    FillStyle fillStyles[2];                              // +0x30C (2 * 0x78)
    bool renderingToScreen;                               // +0x3FC (set last by the constructor)
    GRendererNode textures;                               // +0x400 (empty circular list head)
};
} // namespace Renderer

typedef char Renderer__ScaleformRenderer_off_lock[offsetof(Renderer::ScaleformRenderer, lock) == 0x10 ? 1 : -1];
typedef char Renderer__ScaleformRenderer_off_vertexShaders[offsetof(Renderer::ScaleformRenderer, vertexShaders) == 0x40
                                                               ? 1
                                                               : -1];
typedef char Renderer__ScaleformRenderer_off_currentPixelShader
    [offsetof(Renderer::ScaleformRenderer, currentPixelShader) == 0x104 ? 1 : -1];
typedef char
    Renderer__ScaleformRenderer_off_userMatrix[offsetof(Renderer::ScaleformRenderer, userMatrix) == 0x1C4 ? 1 : -1];
typedef char Renderer__ScaleformRenderer_off_cxform[offsetof(Renderer::ScaleformRenderer, cxform) == 0x20C ? 1 : -1];
typedef char Renderer__ScaleformRenderer_off_stream[offsetof(Renderer::ScaleformRenderer, stream) == 0x23C ? 1 : -1];
typedef char
    Renderer__ScaleformRenderer_off_fillStyles[offsetof(Renderer::ScaleformRenderer, fillStyles) == 0x30C ? 1 : -1];
typedef char
    Renderer__ScaleformRenderer_off_textures[offsetof(Renderer::ScaleformRenderer, textures) == 0x400 ? 1 : -1];
typedef char Renderer__ScaleformRenderer_size[sizeof(Renderer::ScaleformRenderer) == 0x408 ? 1 : -1];

// Free functions defined in ScaleformRenderer.cpp, declared here once for all users.
namespace Renderer
{
void MipDownsample2xA8(int *, int *, unsigned char *);
} // namespace Renderer
