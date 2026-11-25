#pragma once
// Drafted by tools/gen_headers.py for Renderer::GDynamicVertexStream: verify and fix; every line is from what matched files prove.
// sizeof 0xB4 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

namespace Graphics { class IndexRenderStream; }

namespace Renderer {
class GDynamicVertexStream {
public:
    void CopyIndexedTriangles(void* dest, int baseVertex, int stride, int firstIndex, int triangleCount);  // 0x00A26810
    void DrawBitmaps(void* bitmapDescs, int start, int count);  // 0x00A26EC0
    void DrawIndexedPrimitive();  // 0x00A26BE0
    void DrawLineStrip(int lineCount);  // 0x00A26620
    GDynamicVertexStream();  // 0x00A26520
    bool Initialize();  // 0x00A270E0
    void* LockIndices(int count);  // 0x00A26720
    void* LockVertices(volatile int count, int stride);  // 0x00A26670
    bool PrepareIndexedPrimitive(void* drawParams);  // 0x00A26A70
    void ResetSizes();  // 0x00A26590
    void SetIndexData(void* indices, int count);  // 0x00A26600
    void SetVertexData(void* vertices, int count, int format);  // 0x00A265B0
    void UnlockIndices();  // 0x00A267A0
    void UnlockVertices();  // 0x00A26700
    bool UploadVertexRange(int firstVertex, int count);  // 0x00A267C0
    ~GDynamicVertexStream();  // 0x00A269E0

    int unk0;  // +0x0
    int unk4;  // +0x4
    int unk8;  // +0x8: ScaleformRenderer::DrawLineStrip 0x00A20E80 draws only when the dword at renderer+0x244 (stream +0x8) is non-zero
    char pad_000C[0x14];  // +0xC nothing proves a field here
    int unk20;  // +0x20
    char pad_0024[0x8];  // +0x24 nothing proves a field here
    int unk2C;  // +0x2C: DrawLineStrip 0x00A20E80 clears the dword at renderer+0x268 (stream +0x2C) after drawing
    Graphics::IndexRenderStream* unk30;  // +0x30: ScaleformRenderer::SetIndexData 0x00A208E0 (stream at renderer+0x23C) clears it and stores the GraphicsDriver::CreateIndexStream result at renderer+0x26C
    char pad_0034[0x80];  // +0x34 to the end, nothing proves a field
};
}
typedef char Renderer__GDynamicVertexStream_off_unk0[offsetof(Renderer::GDynamicVertexStream, unk0) == 0x0 ? 1 : -1];
typedef char Renderer__GDynamicVertexStream_off_unk4[offsetof(Renderer::GDynamicVertexStream, unk4) == 0x4 ? 1 : -1];
typedef char Renderer__GDynamicVertexStream_off_unk20[offsetof(Renderer::GDynamicVertexStream, unk20) == 0x20 ? 1 : -1];
typedef char Renderer__GDynamicVertexStream_off_unk30[offsetof(Renderer::GDynamicVertexStream, unk30) == 0x30 ? 1 : -1];
typedef char Renderer__GDynamicVertexStream_size[sizeof(Renderer::GDynamicVertexStream) == 0xB4 ? 1 : -1];
