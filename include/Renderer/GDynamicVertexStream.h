#pragma once
#include <stddef.h>

namespace Graphics
{
class Batch;
class IndexRenderStream;
class VertexRenderStream;
} // namespace Graphics

namespace Renderer
{
class GDynamicVertexStream
{
  public:
    void CopyIndexedTriangles(void *dest, int baseVertex, int stride, int firstIndex, int triangleCount); // 0x00A26810
    void DrawBitmaps(void *bitmapDescs, int start, int count);                                            // 0x00A26EC0
    void DrawIndexedPrimitive();                                                                          // 0x00A26BE0
    void DrawLineStrip(int lineCount);                                                                    // 0x00A26620
    GDynamicVertexStream();                                                                               // 0x00A26520
    bool Initialize();                                                                                    // 0x00A270E0
    void *LockIndices(int count);                                                                         // 0x00A26720
    void *LockVertices(volatile int count, int stride);                                                   // 0x00A26670
    bool PrepareIndexedPrimitive(void *drawParams);                                                       // 0x00A26A70
    void ResetSizes();                                                                                    // 0x00A26590
    void SetIndexData(void *indices, int count);                                                          // 0x00A26600
    void SetVertexData(void *vertices, int count, int format);                                            // 0x00A265B0
    void UnlockIndices();                                                                                 // 0x00A267A0
    void UnlockVertices();                                                                                // 0x00A26700
    bool UploadVertexRange(int firstVertex, int count);                                                   // 0x00A267C0
    ~GDynamicVertexStream();                                                                              // 0x00A269E0

    int unk0;                    // +0x0
    int unk4;                    // +0x4
    void *unk8;                  // +0x8: source vertex data
    const unsigned short *unk0C; // +0xC: source indices
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20; // +0x20
    Graphics::VertexRenderStream *unk24;
    Graphics::IndexRenderStream *unk28;
    int unk2C;                          // +0x2C: DrawLineStrip 0x00A20E80 clears the dword at
                                        // renderer+0x268 (stream +0x2C) after drawing
    Graphics::IndexRenderStream *unk30; // +0x30: ScaleformRenderer::SetIndexData 0x00A208E0 (stream at
                                        // renderer+0x23C) clears it and stores the
                                        // GraphicsDriver::CreateIndexStream result at renderer+0x26C
    Graphics::Batch *unk34[4];
    Graphics::Batch *unk44[4];
    Graphics::Batch *unk54;
    int unk58[4];
    Graphics::Batch *unk68[4];
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    unsigned char unk88;
    unsigned char unk89;
    char pad_008A[2];
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    int unkA4;
    int unkA8;
    int unkAC;
    int unkB0;
};
} // namespace Renderer
typedef char Renderer__GDynamicVertexStream_off_unk0[offsetof(Renderer::GDynamicVertexStream, unk0) == 0x0 ? 1 : -1];
typedef char Renderer__GDynamicVertexStream_off_unk4[offsetof(Renderer::GDynamicVertexStream, unk4) == 0x4 ? 1 : -1];
typedef char Renderer__GDynamicVertexStream_off_unk20[offsetof(Renderer::GDynamicVertexStream, unk20) == 0x20 ? 1 : -1];
typedef char Renderer__GDynamicVertexStream_off_unk30[offsetof(Renderer::GDynamicVertexStream, unk30) == 0x30 ? 1 : -1];
typedef char Renderer__GDynamicVertexStream_size[sizeof(Renderer::GDynamicVertexStream) == 0xB4 ? 1 : -1];
