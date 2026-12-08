#pragma once
#include <stddef.h>

namespace Graphics
{
class Batch;
class IndexRenderStream;
class VertexRenderStream;
} // namespace Graphics

namespace D3DDriver
{
struct VertexStreamBinding;
}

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
    bool PrepareIndexedPrimitive(int *drawParams);                                                       // 0x00A26A70
    void ResetSizes();                                                                                    // 0x00A26590
    void SetIndexData(void *indices, int count);                                                          // 0x00A26600
    void SetVertexData(void *vertices, int count, int format);                                            // 0x00A265B0
    void UnlockIndices();                                                                                 // 0x00A267A0
    void UnlockVertices();                                                                                // 0x00A26700
    bool UploadVertexRange(int firstVertex, int count);                                                   // 0x00A267C0
    ~GDynamicVertexStream();                                                                              // 0x00A269E0

    int vertexBytesUsed;                 // +0x0
    int indexBytesUsed;                  // +0x4
    void *sourceVertices;                // +0x8: SetVertexData's vertices
    const unsigned short *sourceIndices; // +0xC: SetIndexData's indices
    int vertexFormat;
    int vertexStride;
    int vertexCount;
    int indexCount;
    int layoutIndex; // +0x20
    Graphics::VertexRenderStream *vertexStream;
    Graphics::IndexRenderStream *indexStream;
    D3DDriver::VertexStreamBinding *cachedVertexData;                     // +0x2C: DrawLineStrip 0x00A20E80 clears the dword at
                                                    // renderer+0x268 (stream +0x2C) after drawing
    Graphics::IndexRenderStream *cachedIndexStream; // +0x30: ScaleformRenderer::SetIndexData 0x00A208E0 (stream at
                                                    // renderer+0x23C) clears it and stores the
                                                    // GraphicsDriver::CreateIndexStream result at renderer+0x26C
    Graphics::Batch *indexedBatches[4];
    Graphics::Batch *primitiveBatches[4];
    Graphics::Batch *lineStripBatch;
    int layoutStrides[4];
    Graphics::Batch *cachedIndexedBatches[4];
    int vertexBufferSize;
    int indexBufferSize;
    int indexWriteOffset;
    int vertexWriteOffset;
    unsigned char verticesUploaded;
    unsigned char indicesUploaded;
    char pad_008A[2];
    int vertexLockOffset;
    int indexLockOffset;
    int vertexLockStride;
    int drawBaseVertex;
    int drawMinIndex;
    int drawNumVertices;
    int drawStartIndex;
    int drawTriangleCount;
    int drawMode;
    int trianglesPerBatch;
};
} // namespace Renderer
typedef char Renderer__GDynamicVertexStream_off_vertexBytesUsed
    [offsetof(Renderer::GDynamicVertexStream, vertexBytesUsed) == 0x0 ? 1 : -1];
typedef char Renderer__GDynamicVertexStream_off_indexBytesUsed
    [offsetof(Renderer::GDynamicVertexStream, indexBytesUsed) == 0x4 ? 1 : -1];
typedef char
    Renderer__GDynamicVertexStream_off_layoutIndex[offsetof(Renderer::GDynamicVertexStream, layoutIndex) == 0x20 ? 1
                                                                                                                 : -1];
typedef char Renderer__GDynamicVertexStream_off_cachedIndexStream
    [offsetof(Renderer::GDynamicVertexStream, cachedIndexStream) == 0x30 ? 1 : -1];
typedef char Renderer__GDynamicVertexStream_size[sizeof(Renderer::GDynamicVertexStream) == 0xB4 ? 1 : -1];
