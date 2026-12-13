#include "PCH/GraphicsPCH.h"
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
#include <d3d9.h>
#include <string.h>
#include <vector>

// Instantiated by BinkVideo.cpp (0x004D7340).
extern template void std::vector<Renderer::VertexStreamEntry>::resize(size_type);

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
    vertexFormat = 0;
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
    drawMode = 0;
    trianglesPerBatch = 0;
}

// FUNCTION: 0x00A265B0
void Renderer::GDynamicVertexStream::SetVertexData(const void *vertices, int count, int format)
{
    sourceVertices = vertices;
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
    unsigned limit = vertexBufferSize;
    unsigned total = stride * count;
    if (total > limit || vertexStream == 0)
    {
        return 0;
    }
    vertexBytesUsed += total;
    if (vertexBytesUsed >= 0xc0000)
    {
        return 0;
    }
    unsigned off = vertexWriteOffset;
    verticesUploaded = 0;
    int flag;
    if ((off + total + stride) < limit)
    {
        vertexWriteOffset += total;
        flag = 0x10;
    }
    else
    {
        off = 0;
        vertexWriteOffset = total;
        flag = 1;
    }
    Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
    void *r = drv->LockBuffer(vertexStream, off, total, flag);
    vertexLockOffset = off;
    vertexLockStride = stride;
    return r;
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
    unsigned n = count * sizeof(*sourceIndices);
    if (n <= indexBufferSize && indexStream != 0)
    {
        indexBytesUsed += n;
        if (indexBytesUsed < 0x30000)
        {
            int off;
            int flag;
            indicesUploaded = 0;
            if (indexBufferSize - indexWriteOffset > n)
            {
                off = indexWriteOffset;
                indexWriteOffset = off + n;
                flag = 0x10;
            }
            else
            {
                off = 0;
                indexWriteOffset = n;
                flag = 1;
            }
            void *r = Graphics::GetCurrentDriver()->LockBuffer(indexStream, off, n, flag);
            indexLockOffset = off;
            return r;
        }
    }
    return 0;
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
    memcpy(dst, static_cast<const char *>(sourceVertices) + vertexStride * firstVertex, vertexStride * count);
    UnlockVertices();
    return true;
}

// The packed x and y fields form the first four bytes of each color vertex.
template <class Vertex> static inline void CopyVertexXY(Vertex &to, const Vertex &from)
{
    memcpy(&to, &from, sizeof(GRenderer::VertexXY16i));
}

// FUNCTION: 0x00A26810
void Renderer::GDynamicVertexStream::CopyIndexedTriangles(void *dest, int baseVertex, int stride, int firstIndex,
                                                          int triangleCount)
{
    const unsigned short *idx = sourceIndices + firstIndex;
    char *bytes = static_cast<char *>(dest);
    const void *base = static_cast<const char *>(sourceVertices) + baseVertex * stride;
    switch (stride)
    {
    case sizeof(GRenderer::VertexXY16i): {
        typedef GRenderer::VertexXY16i Vertex;
        const Vertex *src = static_cast<const Vertex *>(base);
        Vertex *out = static_cast<Vertex *>(dest);
        if (triangleCount > 0)
        {
            do
            {
                out[0] = src[idx[0]];
                out[1] = src[idx[1]];
                out[2] = src[idx[2]];
                idx += 3;
                out += 3;
                --triangleCount;
            } while (triangleCount != 0);
        }
        break;
    }
    case sizeof(GRenderer::VertexXY16iC32): {
        typedef GRenderer::VertexXY16iC32 Vertex;
        const Vertex *src = static_cast<const Vertex *>(base);
        Vertex *out = static_cast<Vertex *>(dest);
        if (triangleCount > 0)
        {
            do
            {
                CopyVertexXY(out[0], src[*idx]);
                out[0].Color = src[*idx].Color;
                ++idx;
                CopyVertexXY(out[1], src[*idx]);
                out[1].Color = src[*idx].Color;
                ++idx;
                CopyVertexXY(out[2], src[*idx]);
                out[2].Color = src[*idx].Color;
                ++idx;
                out += 3;
                --triangleCount;
            } while (triangleCount != 0);
        }
        break;
    }
    case sizeof(GRenderer::VertexXY16iCF32): {
        typedef GRenderer::VertexXY16iCF32 Vertex;
        const Vertex *src = static_cast<const Vertex *>(base);
        Vertex *out = static_cast<Vertex *>(dest);
        if (triangleCount > 0)
        {
            do
            {
                CopyVertexXY(out[0], src[*idx]);
                out[0].Color = src[*idx].Color;
                out[0].Factors = src[*idx].Factors;
                ++idx;
                CopyVertexXY(out[1], src[*idx]);
                out[1].Color = src[*idx].Color;
                out[1].Factors = src[*idx].Factors;
                ++idx;
                CopyVertexXY(out[2], src[*idx]);
                out[2].Color = src[*idx].Color;
                out[2].Factors = src[*idx].Factors;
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
            const char *src = static_cast<const char *>(base);
            int count = triangleCount;
            do
            {
                memcpy(bytes, src + *idx * stride, stride);
                ++idx;
                memcpy(bytes, src + *idx * stride, stride);
                ++idx;
                memcpy(bytes, src + *idx * stride, stride);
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
    unsigned count = vertexCount;
    if (count < 0x20)
    {
        drawMode = 3;
        trianglesPerBatch = static_cast<unsigned>(vertexBufferSize) / (vertexStride * 3);
        return true;
    }
    if (verticesUploaded == 0)
    {
        int stride = vertexStride;
        unsigned capacity = vertexBufferSize;
        if ((stride * count) > capacity)
        {
            drawMode = 3;
            trianglesPerBatch = capacity / (stride * 3);
            return true;
        }
        void *p = LockVertices(vertexCount, stride);
        if (p)
        {
            const int *__restrict count = &vertexCount;
            memcpy(p, sourceVertices, *count * vertexStride);
            UnlockVertices();
            verticesUploaded = 1;
        }
        else
        {
            drawMode = 0;
            return false;
        }
    }
    if (indicesUploaded == 0)
    {
        if (indexCount * sizeof(*sourceIndices) > indexBufferSize)
        {
            trianglesPerBatch = indexBufferSize / (3 * sizeof(*sourceIndices));
            drawMode = 2;
            return true;
        }
        void *p = LockIndices(indexCount);
        if (p == 0)
        {
            goto fail;
        }
        memcpy(p, sourceIndices, indexCount * sizeof(*sourceIndices));
        UnlockIndices();
        indicesUploaded = 1;
    }
    drawMode = 1;
    return true;
fail:
    drawMode = 0;
    return false;
}

// FUNCTION: 0x00A26BE0
void Renderer::GDynamicVertexStream::DrawIndexedPrimitive()
{
    Graphics::Batch *batch = 0;
    int done;
    int n;
    if (g_scaleformVertexCacheEnabled == 0 || cachedVertexData == 0 || cachedIndexStream == 0)
    {
        int mode = drawMode;
        if (mode == 1)
        {
            batch = indexedBatches[layoutIndex];
            batch->SetFirstVertex(drawBaseVertex);
            batch->SetMinVertexIndex(drawMinIndex);
            batch->SetVertexCount(drawNumVertices);
            batch->SetStartIndex((indexLockOffset / sizeof(*sourceIndices)) + drawStartIndex);
            batch->SetElementCount(drawTriangleCount * 3);
        }
        else if (mode == 3)
        {
            batch = primitiveBatches[layoutIndex];
            done = 0;
            int total = drawTriangleCount;
            if (0 < total)
            {
                do
                {
                    int limit = trianglesPerBatch;
                    n = Limit(total - done, limit);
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
        else if (mode == 2)
        {
            batch = indexedBatches[layoutIndex];
            int total = drawTriangleCount;
            done = 0;
            if (0 < total)
            {
                do
                {
                    n = Limit(total - done, trianglesPerBatch);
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
    // Layout 1 in Initialize binds two FLOAT2 elements and one UBYTE4N color.
    struct BitmapVertex
    {
        float x, y, u, v;
        GColor color;
    };
    int batchSize = 0;
    int written = 0;
    int bitmapIndex = 0;
    if (0 < count)
    {
        do
        {
            batchSize = Limit((count - bitmapIndex) * 6, 0x480);
            void *verts = LockVertices(batchSize, sizeof(BitmapVertex));
            if (verts == 0)
            {
                return;
            }
            written = 0;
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
    vertexBufferSize = 0xc0000;
    indexBufferSize = 0x30000;
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();

    vertexStream = driver->CreateVertexStream(0, vertexBufferSize, 3, 1, 0, 0);
    indexStream = driver->CreateIndexStream(0, indexBufferSize, 3, 0);
    ECBase::ECDynArray<VertexStreamEntry> streams(0);
    streams.resize(1);
    streams[0].byteOffset = 0;
    streams[0].offset = 0;
    streams[0].stream = vertexStream;

    GraphicsStructures::VertexElement elems[4];

    elems[0].offset = 0;
    elems[0].stream = 0;
    elems[0].type = D3DDECLTYPE_SHORT2;
    elems[0].usage = D3DDECLUSAGE_POSITION;
    elems[0].usageIndex = 0;
    elems[1].stream = -1;
    streams[0].stride = 4;
    layoutStrides[0] = 4;
    ECBase::ECDynArray<VertexStreamEntry> empty(0);
    cachedIndexedBatches[0] = driver->CreateIndexedBatch(0, &empty, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    indexedBatches[0] = driver->CreateIndexedBatch(indexStream, &streams, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    primitiveBatches[0] = driver->CreateBatchWithPrimitive(&streams, 3, 0, 0, 0, elems, 1);
    lineStripBatch = driver->CreateBatchWithPrimitive(&streams, 1, 4, 0, 0, elems, 1);

    elems[0].offset = 0;
    elems[0].stream = 0;
    elems[0].type = D3DDECLTYPE_FLOAT2;
    elems[0].usage = D3DDECLUSAGE_POSITION;
    elems[0].usageIndex = 0;
    elems[1].offset = 8;
    elems[1].stream = 0;
    elems[1].type = D3DDECLTYPE_FLOAT2;
    elems[1].usage = D3DDECLUSAGE_TEXCOORD;
    elems[1].usageIndex = 0;
    elems[2].offset = 16;
    elems[2].stream = 0;
    elems[2].type = D3DDECLTYPE_UBYTE4N;
    elems[2].usage = D3DDECLUSAGE_COLOR;
    elems[2].usageIndex = 0;
    elems[3].stream = -1;
    streams[0].stride = 20;
    layoutStrides[1] = 20;
    primitiveBatches[1] = driver->CreateBatchWithPrimitive(&streams, 1, 0, 0, 0, elems, 1);
    cachedIndexedBatches[1] = 0;
    indexedBatches[1] = 0;

    elems[0].offset = 0;
    elems[0].stream = 0;
    elems[0].type = D3DDECLTYPE_SHORT2;
    elems[0].usage = D3DDECLUSAGE_POSITION;
    elems[0].usageIndex = 0;
    elems[1].offset = 4;
    elems[1].stream = 0;
    elems[1].type = D3DDECLTYPE_UBYTE4N;
    elems[1].usage = D3DDECLUSAGE_COLOR;
    elems[1].usageIndex = 0;
    elems[2].stream = -1;
    streams[0].stride = 8;
    layoutStrides[2] = 8;
    cachedIndexedBatches[2] = driver->CreateIndexedBatch(0, &empty, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    indexedBatches[2] = driver->CreateIndexedBatch(indexStream, &streams, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    primitiveBatches[2] = driver->CreateBatchWithPrimitive(&streams, 3, 0, 0, 0, elems, 1);

    elems[0].offset = 0;
    elems[0].stream = 0;
    elems[0].type = D3DDECLTYPE_SHORT2;
    elems[0].usage = D3DDECLUSAGE_POSITION;
    elems[0].usageIndex = 0;
    elems[1].offset = 4;
    elems[1].stream = 0;
    elems[1].type = D3DDECLTYPE_UBYTE4N;
    elems[1].usage = D3DDECLUSAGE_COLOR;
    elems[1].usageIndex = 0;
    elems[2].offset = 8;
    elems[2].stream = 0;
    elems[2].type = D3DDECLTYPE_UBYTE4N;
    elems[2].usage = D3DDECLUSAGE_TEXCOORD;
    elems[2].usageIndex = 0;
    elems[3].stream = -1;
    streams[0].stride = 12;
    layoutStrides[3] = 12;
    cachedIndexedBatches[3] = driver->CreateIndexedBatch(0, &empty, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    indexedBatches[3] = driver->CreateIndexedBatch(indexStream, &streams, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    primitiveBatches[3] = driver->CreateBatchWithPrimitive(&streams, 3, 0, 0, 0, elems, 1);

    indexWriteOffset = 0;
    vertexWriteOffset = 0;
    verticesUploaded = 0;
    indicesUploaded = 0;
    vertexLockOffset = 0;
    indexLockOffset = 0;
    vertexLockStride = 0;
    drawMode = 0;
    trianglesPerBatch = 0;

    return true;
}
