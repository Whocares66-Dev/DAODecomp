#include "PCH/GraphicsPCH.h"
#include "Graphics/Format.h"
#include "Graphics/PrimitiveType.h"
#include "Renderer/GDynamicVertexStream.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/VertexStreamList.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "Graphics/VertexRenderStream.h"
#include "D3DDriver/D3DBatch.h"
#include "Graphics.h"
#include "Graphics/Batch.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/LockFlags.h"
#include "Graphics/ResourceUsage.h"
#include <d3d9.h>
#include <stddef.h>
#include <string.h>
#include <vector>

// Instantiated by BinkVideo.cpp (0x004D7340).
extern template void std::vector<Renderer::VertexStreamEntry>::resize(size_type);

namespace
{
// Layout 1 in Initialize binds two FLOAT2 elements and one UBYTE4N color.
struct BitmapVertex
{
    float x, y, u, v;
    GColor color;
};

const int VertexBufferBytes = 768 * 1024;
const int IndexBufferBytes = 192 * 1024;

enum DrawMode
{
    NoDraw = 0,
    DrawIndexed = 1,
    StreamIndices = 2,
    ExpandIndices = 3
};

} // namespace

inline int Limit(int count, int limit)
{
    return count < limit ? count : limit;
}

extern bool g_scaleformVertexCacheEnabled;

// FUNCTION: 0x00A26520
Renderer::GDynamicVertexStream::GDynamicVertexStream()
{
    drawBaseVertex = 0;
    drawMinIndex = 0;
    drawNumVertices = 0;
    drawStartIndex = 0;
    drawTriangleCount = 0;
    sourceVertices = 0;
    sourceIndices = 0;
    vertexFormat = GRenderer::Vertex_None;
    vertexCount = 0;
    indexCount = 0;
    indexWriteOffset = 0;
    vertexWriteOffset = 0;
    verticesUploaded = 0;
    indicesUploaded = 0;
    vertexLockOffset = 0;
    indexLockOffset = 0;
    vertexStream = 0;
    indexStream = 0;
    cachedVertexData = 0;
    cachedIndexStream = 0;
    vertexBytesUsed = 0;
    indexBytesUsed = 0;
}

// FUNCTION: 0x00A26590
void Renderer::GDynamicVertexStream::ResetSizes()
{
    vertexBufferSize = 0;
    indexBufferSize = 0;
    drawMode = NoDraw;
    trianglesPerBatch = 0;
}

// FUNCTION: 0x00A265B0
void Renderer::GDynamicVertexStream::SetVertexData(const void *vertices, int count, GRenderer::VertexFormat format)
{
    sourceVertices = static_cast<const char *>(vertices);
    vertexCount = count;
    vertexFormat = format;
    verticesUploaded = 0;
    vertexStride = sizeof(GRenderer::VertexXY16i);
    switch (format)
    {
    case GRenderer::Vertex_None:
        vertexStride = 0;
        break;
    case GRenderer::Vertex_XY16iC32:
        vertexStride = sizeof(GRenderer::VertexXY16iC32);
        break;
    case GRenderer::Vertex_XY16iCF32:
        vertexStride = sizeof(GRenderer::VertexXY16iCF32);
        break;
    }
}

// FUNCTION: 0x00A26600
void Renderer::GDynamicVertexStream::SetIndexData(const void *indices, int count)
{
    sourceIndices = static_cast<const unsigned short *>(indices);
    indexCount = count;
    indicesUploaded = 0;
}

// FUNCTION: 0x00A26620
void Renderer::GDynamicVertexStream::DrawLineStrip(int lineCount)
{
    lineStripBatch->SetFirstVertex(0);
    lineStripBatch->SetElementCount(lineCount + 1);
    Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
    drv->DrawBatch(lineStripBatch, 1, vertexLockOffset, 0, 0);
}

// FUNCTION: 0x00A26670
void *Renderer::GDynamicVertexStream::LockVertices(int count, int stride)
{
    const unsigned capacity = vertexBufferSize;
    const unsigned bytes = stride * count;
    if (bytes > capacity || vertexStream == 0)
        return 0;

    vertexBytesUsed += bytes;
    if (vertexBytesUsed >= VertexBufferBytes)
        return 0;

    unsigned offset = vertexWriteOffset;
    verticesUploaded = 0;
    Graphics::LockFlags mode;
    if (offset + bytes + stride < capacity)
    {
        vertexWriteOffset += bytes;
        mode = Graphics::LockNoOverwrite;
    }
    else
    {
        offset = 0;
        vertexWriteOffset = bytes;
        mode = Graphics::LockDiscard;
    }
    void *vertices = Graphics::GetCurrentDriver()->LockBuffer(vertexStream, offset, bytes, mode);
    vertexLockOffset = offset;
    vertexLockStride = stride;
    return vertices;
}

// FUNCTION: 0x00A26700
void Renderer::GDynamicVertexStream::UnlockVertices()
{
    Graphics::GraphicsDriver *driver = Graphics::GetCurrentDriver();
    driver->UnlockBuffer(vertexStream);
}

// FUNCTION: 0x00A26720
void *Renderer::GDynamicVertexStream::LockIndices(int count)
{
    const unsigned capacity = indexBufferSize;
    const unsigned bytes = count * sizeof(*sourceIndices);
    if (bytes > capacity || indexStream == 0)
        return 0;

    indexBytesUsed += bytes;
    if (indexBytesUsed >= IndexBufferBytes)
        return 0;

    unsigned offset;
    indicesUploaded = 0;
    Graphics::LockFlags mode;
    if (capacity - indexWriteOffset > bytes)
    {
        offset = indexWriteOffset;
        indexWriteOffset = offset + bytes;
        mode = Graphics::LockNoOverwrite;
    }
    else
    {
        offset = 0;
        indexWriteOffset = bytes;
        mode = Graphics::LockDiscard;
    }
    void *indices = Graphics::GetCurrentDriver()->LockBuffer(indexStream, offset, bytes, mode);
    indexLockOffset = offset;
    return indices;
}

// FUNCTION: 0x00A267A0
void Renderer::GDynamicVertexStream::UnlockIndices()
{
    Graphics::GraphicsDriver *driver = Graphics::GetCurrentDriver();
    driver->UnlockBuffer(indexStream);
}

// FUNCTION: 0x00A267C0
bool Renderer::GDynamicVertexStream::UploadVertexRange(int firstVertex, int count)
{
    void *dst = LockVertices(count, vertexStride);
    if (dst == 0)
    {
        return false;
    }
    memcpy(dst, sourceVertices + vertexStride * firstVertex, vertexStride * count);
    UnlockVertices();
    return true;
}

// The packed x and y fields form the first four bytes of each color vertex.
template <class Vertex> static inline void CopyVertexXY(Vertex &to, const Vertex &from)
{
    memcpy(&to, &from, sizeof(GRenderer::VertexXY16i));
}

template <class Vertex> static inline const Vertex &IndexedVertex(const void *base, unsigned short index)
{
    return static_cast<const Vertex *>(base)[index];
}

// The packed formats read the index again after each four-byte write.
template <class Vertex>
static inline UInt32 CopyXYAndReadColor(Vertex &out, const void *base, const unsigned short &index)
{
    CopyVertexXY(out, IndexedVertex<Vertex>(base, index));
    return IndexedVertex<Vertex>(base, index).Color;
}

// FUNCTION: 0x00A26810
void Renderer::GDynamicVertexStream::CopyIndexedTriangles(void *dest, int baseVertex, int stride, int firstIndex,
                                                          int triangleCount)
{
    const unsigned short *idx = sourceIndices + firstIndex;
    char *bytes = static_cast<char *>(dest);
    const char *base = sourceVertices + baseVertex * stride;
    switch (stride)
    {
    case sizeof(GRenderer::VertexXY16i): {
        typedef GRenderer::VertexXY16i Vertex;
        Vertex *out = static_cast<Vertex *>(dest);
        if (triangleCount > 0)
        {
            do
            {
                out[0] = IndexedVertex<Vertex>(base, idx[0]);
                out[1] = IndexedVertex<Vertex>(base, idx[1]);
                out[2] = IndexedVertex<Vertex>(base, idx[2]);
                idx += 3;
                out += 3;
                --triangleCount;
            } while (triangleCount != 0);
        }
        break;
    }
    case sizeof(GRenderer::VertexXY16iC32): {
        typedef GRenderer::VertexXY16iC32 Vertex;
        Vertex *out = static_cast<Vertex *>(dest);
        if (triangleCount > 0)
        {
            do
            {
                out[0].Color = CopyXYAndReadColor(out[0], base, *idx);
                ++idx;
                out[1].Color = CopyXYAndReadColor(out[1], base, *idx);
                ++idx;
                out[2].Color = CopyXYAndReadColor(out[2], base, *idx);
                ++idx;
                out += 3;
                --triangleCount;
            } while (triangleCount != 0);
        }
        break;
    }
    case sizeof(GRenderer::VertexXY16iCF32): {
        typedef GRenderer::VertexXY16iCF32 Vertex;
        Vertex *out = static_cast<Vertex *>(dest);
        if (triangleCount > 0)
        {
            do
            {
                out[0].Color = CopyXYAndReadColor(out[0], base, *idx);
                out[0].Factors = IndexedVertex<Vertex>(base, *idx).Factors;
                ++idx;
                out[1].Color = CopyXYAndReadColor(out[1], base, *idx);
                out[1].Factors = IndexedVertex<Vertex>(base, *idx).Factors;
                ++idx;
                out[2].Color = CopyXYAndReadColor(out[2], base, *idx);
                out[2].Factors = IndexedVertex<Vertex>(base, *idx).Factors;
                ++idx;
                out += 3;
                --triangleCount;
            } while (triangleCount != 0);
        }
        break;
    }
    // The generic path writes all three vertices to the same address.
    default:
        if (triangleCount > 0)
        {
            int count = triangleCount;
            do
            {
                memcpy(bytes, base + *idx * stride, stride);
                ++idx;
                memcpy(bytes, base + *idx * stride, stride);
                ++idx;
                memcpy(bytes, base + *idx * stride, stride);
                ++idx;
                bytes += stride * 3;
                --count;
            } while (count != 0);
        }
        break;
    }
}

// FUNCTION: 0x00A269E0
Renderer::GDynamicVertexStream::~GDynamicVertexStream()
{
    ResetSizes();
    for (int i = 0; i < 4; ++i)
    {
        Graphics::GetSubmitDriver()->DestroyBatch(cachedIndexedBatches[i]);
        Graphics::GetSubmitDriver()->DestroyBatch(indexedBatches[i]);
        Graphics::GetSubmitDriver()->DestroyBatch(primitiveBatches[i]);
    }
    Graphics::GetSubmitDriver()->DestroyBatch(lineStripBatch);
    Graphics::GetSubmitDriver()->DestroyStream(vertexStream);
    Graphics::GetSubmitDriver()->DestroyStream(indexStream);
}

// FUNCTION: 0x00A26A70
bool Renderer::GDynamicVertexStream::PrepareIndexedPrimitive(int *params)
{
    drawBaseVertex = params[0];
    drawMinIndex = params[1];
    drawNumVertices = params[2];
    drawStartIndex = params[3];
    drawTriangleCount = params[4];
    if (g_scaleformVertexCacheEnabled != 0 && cachedVertexData != 0 && cachedIndexStream != 0)
    {
        return true;
    }
    const unsigned totalVertices = vertexCount;
    if (totalVertices < 0x20)
    {
        drawMode = ExpandIndices;
        trianglesPerBatch = vertexBufferSize / (vertexStride * 3u);
        return true;
    }
    if (verticesUploaded == 0)
    {
        const int stride = vertexStride;
        const unsigned capacity = vertexBufferSize;
        if ((stride * totalVertices) > capacity)
        {
            drawMode = ExpandIndices;
            trianglesPerBatch = capacity / (stride * 3);
            return true;
        }
        void *vertices = LockVertices(vertexCount, stride);
        if (vertices)
        {
            const int *__restrict count = &vertexCount;
            memcpy(vertices, sourceVertices, *count * vertexStride);
            UnlockVertices();
            verticesUploaded = 1;
        }
        else
        {
            drawMode = NoDraw;
            return false;
        }
    }
    if (indicesUploaded == 0)
    {
        const unsigned capacity = indexBufferSize;
        if (indexCount * sizeof(*sourceIndices) > capacity)
        {
            trianglesPerBatch = capacity / (3 * sizeof(*sourceIndices));
            drawMode = StreamIndices;
            return true;
        }
        void *indices = LockIndices(indexCount);
        if (indices == 0)
        {
            drawMode = NoDraw;
            return false;
        }
        memcpy(indices, sourceIndices, indexCount * sizeof(*sourceIndices));
        UnlockIndices();
        indicesUploaded = 1;
    }
    drawMode = DrawIndexed;
    return true;
}

// FUNCTION: 0x00A26BE0
void Renderer::GDynamicVertexStream::DrawIndexedPrimitive()
{
    Graphics::Batch *batch = 0;
    if (g_scaleformVertexCacheEnabled == 0 || cachedVertexData == 0 || cachedIndexStream == 0)
    {
        int mode = drawMode;
        if (mode == DrawIndexed)
        {
            batch = indexedBatches[layoutIndex];
            batch->SetFirstVertex(drawBaseVertex);
            batch->SetMinVertexIndex(drawMinIndex);
            batch->SetVertexCount(drawNumVertices);
            batch->SetStartIndex((indexLockOffset / sizeof(*sourceIndices)) + drawStartIndex);
            batch->SetElementCount(drawTriangleCount * 3);
        }
        else if (mode == ExpandIndices)
        {
            batch = primitiveBatches[layoutIndex];
            int done = 0;
            int total = drawTriangleCount;
            if (0 < total)
            {
                do
                {
                    int limit = trianglesPerBatch;
                    int n = Limit(total - done, limit);
                    void *p = LockVertices(n * 3, vertexStride);
                    if (p == 0)
                    {
                        return;
                    }
                    CopyIndexedTriangles(p, drawBaseVertex, vertexStride, done * 3 + drawStartIndex, n);
                    UnlockVertices();
                    batch->SetFirstVertex(0);
                    batch->SetElementCount(n * 3);
                    total = drawTriangleCount;
                    done += n;
                } while (done < total);
            }
        }
        else if (mode == StreamIndices)
        {
            batch = indexedBatches[layoutIndex];
            int total = drawTriangleCount;
            int done = 0;
            if (0 < total)
            {
                do
                {
                    int n = Limit(total - done, trianglesPerBatch);
                    void *p = LockIndices(n * 3);
                    if (p == 0)
                    {
                        return;
                    }
                    memcpy(p, sourceIndices + drawStartIndex + done * 3, n * 3 * sizeof(*sourceIndices));
                    UnlockIndices();
                    batch->SetFirstVertex(drawBaseVertex);
                    batch->SetMinVertexIndex(drawMinIndex);
                    batch->SetVertexCount(drawNumVertices);
                    batch->SetStartIndex(indexLockOffset / sizeof(*sourceIndices));
                    batch->SetElementCount(n * 3);
                    total = drawTriangleCount;
                    done += n;
                } while (done < total);
            }
        }
    }
    else
    {
        batch = cachedIndexedBatches[layoutIndex];
        batch->SetFirstVertex(drawBaseVertex);
        batch->SetMinVertexIndex(drawMinIndex);
        batch->SetVertexCount(drawNumVertices);
        batch->SetStartIndex(drawStartIndex);
        batch->SetElementCount(drawTriangleCount * 3);
        cachedVertexData->stride = layoutStrides[layoutIndex];
    }

    if (g_scaleformVertexCacheEnabled == 0 || cachedVertexData == 0 || cachedIndexStream == 0)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
        drv->DrawBatch(batch, 1, vertexLockOffset, 0, 0);
    }
    else if (layoutStrides[layoutIndex] != 0 && 0 < drawNumVertices)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
        drv->DrawBatch(batch, 1, 0, cachedVertexData, cachedIndexStream);
        return;
    }
}

// FUNCTION: 0x00A26EC0
void Renderer::GDynamicVertexStream::DrawBitmaps(const GRenderer::BitmapDesc *bitmaps, int start, int count)
{
    int bitmapIndex = 0;
    if (0 < count)
    {
        do
        {
            const int batchSize = Limit((count - bitmapIndex) * 6, 0x480);
            void *verts = LockVertices(batchSize, sizeof(BitmapVertex));
            if (verts == 0)
            {
                return;
            }
            int written = 0;
            if (0 < batchSize)
            {
                for (int cursor = start + bitmapIndex; written < batchSize; ++cursor, written += 6)
                {
                    if (bitmapIndex >= count)
                    {
                        break;
                    }
                    const GRenderer::BitmapDesc &bitmap = bitmaps[cursor];
                    BitmapVertex *out = static_cast<BitmapVertex *>(verts) + written;
                    BitmapVertex &topRight = out[1];
                    {
                        float y = bitmap.Coords.Top;
                        GColor color = bitmap.Color;
                        float u = bitmap.TextureCoords.Left;
                        float v = bitmap.TextureCoords.Top;
                        out[0].x = bitmap.Coords.Left;
                        out[0].y = y;
                        out[0].u = u;
                        out[0].v = v;
                        out[0].color = color;
                    }

                    {
                        float y = bitmap.Coords.Top;
                        GColor color = bitmap.Color;
                        float u = bitmap.TextureCoords.Right;
                        float v = bitmap.TextureCoords.Top;
                        float right = bitmap.Coords.Right;
                        topRight.x = right;
                        topRight.y = y;
                        topRight.u = u;
                        topRight.v = v;
                        topRight.color = color;
                    }

                    {
                        float y = bitmap.Coords.Bottom;
                        GColor color = bitmap.Color;
                        float u = bitmap.TextureCoords.Left;
                        float v = bitmap.TextureCoords.Bottom;
                        out[2].x = bitmap.Coords.Left;
                        out[2].y = y;
                        out[2].u = u;
                        out[2].v = v;
                        out[2].color = color;
                    }

                    {
                        float y = bitmap.Coords.Bottom;
                        GColor color = bitmap.Color;
                        float u = bitmap.TextureCoords.Left;
                        float v = bitmap.TextureCoords.Bottom;
                        out[3].x = bitmap.Coords.Left;
                        out[3].y = y;
                        out[3].u = u;
                        out[3].v = v;
                        out[3].color = color;
                    }

                    {
                        float y = bitmap.Coords.Top;
                        GColor color = bitmap.Color;
                        float u = bitmap.TextureCoords.Right;
                        float v = bitmap.TextureCoords.Top;
                        out[4].x = bitmap.Coords.Right;
                        out[4].y = y;
                        out[4].u = u;
                        out[4].v = v;
                        out[4].color = color;
                    }

                    {
                        GColor color = bitmap.Color;
                        float y = bitmap.Coords.Bottom;
                        ++bitmapIndex;
                        float u = bitmap.TextureCoords.Right;
                        float v = bitmap.TextureCoords.Bottom;
                        out[5].x = bitmap.Coords.Right;
                        out[5].y = y;
                        out[5].u = u;
                        out[5].v = v;
                        out[5].color = color;
                    }
                }
            }
            UnlockVertices();
            if (written != 0)
            {
                Graphics::Batch *buf = primitiveBatches[1];
                buf->SetFirstVertex(0);
                buf->SetElementCount(written);
                Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
                drv->DrawBatch(buf, 1, vertexLockOffset, 0, 0);
            }
        } while (bitmapIndex < count);
    }
}

// FUNCTION: 0x00A270E0
bool Renderer::GDynamicVertexStream::Initialize()
{
    vertexBufferSize = VertexBufferBytes;
    indexBufferSize = IndexBufferBytes;
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();

    const unsigned usage = Graphics::UsageDynamic | Graphics::UsageWriteOnly;
    vertexStream = driver->CreateVertexStream(0, vertexBufferSize, usage, 1, false, false);
    indexStream = driver->CreateIndexStream(0, indexBufferSize, usage, Graphics::IndexFormat16);
    ECBase::ECDynArray<VertexStreamEntry> streams(0);
    streams.resize(1);
    streams[0].byteOffset = 0;
    streams[0].number = 0;
    streams[0].stream = vertexStream;

    GraphicsStructures::VertexElement elems[4];

    elems[0].offset = offsetof(GRenderer::VertexXY16i, x);
    elems[0].stream = 0;
    elems[0].type = D3DDECLTYPE_SHORT2;
    elems[0].usage = D3DDECLUSAGE_POSITION;
    elems[0].usageIndex = 0;
    elems[1].stream = -1;
    streams[0].stride = sizeof(GRenderer::VertexXY16i);
    layoutStrides[0] = sizeof(GRenderer::VertexXY16i);
    ECBase::ECDynArray<VertexStreamEntry> empty(0);
    cachedIndexedBatches[0] =
        driver->CreateIndexedBatch(0, &empty, 3, Graphics::PrimitiveTriangleList, 0, 0, 0, elems, 128, 0, 1);
    indexedBatches[0] = driver->CreateIndexedBatch(indexStream, &streams, 3, Graphics::PrimitiveTriangleList, 0, 0, 0,
                                                   elems, 128, 0, 1);
    primitiveBatches[0] =
        driver->CreateBatchWithPrimitive(&streams, 3, Graphics::PrimitiveTriangleList, 0, 0, elems, 1);
    lineStripBatch = driver->CreateBatchWithPrimitive(&streams, 1, Graphics::PrimitiveLineStrip, 0, 0, elems, 1);

    elems[0].offset = offsetof(BitmapVertex, x);
    elems[0].stream = 0;
    elems[0].type = D3DDECLTYPE_FLOAT2;
    elems[0].usage = D3DDECLUSAGE_POSITION;
    elems[0].usageIndex = 0;
    elems[1].offset = offsetof(BitmapVertex, u);
    elems[1].stream = 0;
    elems[1].type = D3DDECLTYPE_FLOAT2;
    elems[1].usage = D3DDECLUSAGE_TEXCOORD;
    elems[1].usageIndex = 0;
    elems[2].offset = offsetof(BitmapVertex, color);
    elems[2].stream = 0;
    elems[2].type = D3DDECLTYPE_UBYTE4N;
    elems[2].usage = D3DDECLUSAGE_COLOR;
    elems[2].usageIndex = 0;
    elems[3].stream = -1;
    streams[0].stride = sizeof(BitmapVertex);
    layoutStrides[1] = sizeof(BitmapVertex);
    primitiveBatches[1] =
        driver->CreateBatchWithPrimitive(&streams, 1, Graphics::PrimitiveTriangleList, 0, 0, elems, 1);
    cachedIndexedBatches[1] = 0;
    indexedBatches[1] = 0;

    elems[0].offset = offsetof(GRenderer::VertexXY16iC32, x);
    elems[0].stream = 0;
    elems[0].type = D3DDECLTYPE_SHORT2;
    elems[0].usage = D3DDECLUSAGE_POSITION;
    elems[0].usageIndex = 0;
    elems[1].offset = offsetof(GRenderer::VertexXY16iC32, Color);
    elems[1].stream = 0;
    elems[1].type = D3DDECLTYPE_UBYTE4N;
    elems[1].usage = D3DDECLUSAGE_COLOR;
    elems[1].usageIndex = 0;
    elems[2].stream = -1;
    streams[0].stride = sizeof(GRenderer::VertexXY16iC32);
    layoutStrides[2] = sizeof(GRenderer::VertexXY16iC32);
    cachedIndexedBatches[2] =
        driver->CreateIndexedBatch(0, &empty, 3, Graphics::PrimitiveTriangleList, 0, 0, 0, elems, 128, 0, 1);
    indexedBatches[2] = driver->CreateIndexedBatch(indexStream, &streams, 3, Graphics::PrimitiveTriangleList, 0, 0, 0,
                                                   elems, 128, 0, 1);
    primitiveBatches[2] =
        driver->CreateBatchWithPrimitive(&streams, 3, Graphics::PrimitiveTriangleList, 0, 0, elems, 1);

    elems[0].offset = offsetof(GRenderer::VertexXY16iCF32, x);
    elems[0].stream = 0;
    elems[0].type = D3DDECLTYPE_SHORT2;
    elems[0].usage = D3DDECLUSAGE_POSITION;
    elems[0].usageIndex = 0;
    elems[1].offset = offsetof(GRenderer::VertexXY16iCF32, Color);
    elems[1].stream = 0;
    elems[1].type = D3DDECLTYPE_UBYTE4N;
    elems[1].usage = D3DDECLUSAGE_COLOR;
    elems[1].usageIndex = 0;
    elems[2].offset = offsetof(GRenderer::VertexXY16iCF32, Factors);
    elems[2].stream = 0;
    elems[2].type = D3DDECLTYPE_UBYTE4N;
    elems[2].usage = D3DDECLUSAGE_TEXCOORD;
    elems[2].usageIndex = 0;
    elems[3].stream = -1;
    streams[0].stride = sizeof(GRenderer::VertexXY16iCF32);
    layoutStrides[3] = sizeof(GRenderer::VertexXY16iCF32);
    cachedIndexedBatches[3] =
        driver->CreateIndexedBatch(0, &empty, 3, Graphics::PrimitiveTriangleList, 0, 0, 0, elems, 128, 0, 1);
    indexedBatches[3] = driver->CreateIndexedBatch(indexStream, &streams, 3, Graphics::PrimitiveTriangleList, 0, 0, 0,
                                                   elems, 128, 0, 1);
    primitiveBatches[3] =
        driver->CreateBatchWithPrimitive(&streams, 3, Graphics::PrimitiveTriangleList, 0, 0, elems, 1);

    indexWriteOffset = 0;
    vertexWriteOffset = 0;
    verticesUploaded = 0;
    indicesUploaded = 0;
    vertexLockOffset = 0;
    indexLockOffset = 0;
    vertexLockStride = 0;
    drawMode = NoDraw;
    trianglesPerBatch = 0;

    return true;
}
