extern unsigned char DAT_00c4bde4;

__forceinline int Limit(int count, int limit)
{
    return count < limit ? count : limit;
}

#include "Renderer/GDynamicVertexStream.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/VertexStreamList.h"

#include <string.h>

#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Graphics.h"
#include "Graphics/Batch.h"
#include "Graphics/GraphicsDriver.h"

template <> ECBase::ECDynArray<Renderer::VertexStreamEntry>::ECDynArray(unsigned int);
template <> void std::vector<Renderer::VertexStreamEntry>::resize(size_type);
template <> void std::vector<Renderer::VertexStreamEntry>::_Tidy() throw();
template <> inline ECBase::ECDynArray<Renderer::VertexStreamEntry>::~ECDynArray()
{
}

extern bool DAT_00C4BDE4;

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
void Renderer::GDynamicVertexStream::SetVertexData(void *vertices, int count, int format)
{
    sourceVertices = vertices;
    vertexCount = count;
    vertexFormat = format;
    verticesUploaded = 0;
    vertexStride = 4;
    switch (format)
    {
    case 0:
        vertexStride = 0;
        break;
    case 3:
        vertexStride = 8;
        break;
    case 4:
        vertexStride = 0xc;
        break;
    }
}

// FUNCTION: 0x00A26600
void Renderer::GDynamicVertexStream::SetIndexData(void *indices, int count)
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
    Graphics::GraphicsDriver *drv = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
    drv->DrawBatch(lineStripBatch, 1, vertexLockOffset, 0, 0);
}

// FUNCTION: 0x00A26670
void *Renderer::GDynamicVertexStream::LockVertices(volatile int count, int stride)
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
    if ((unsigned)(off + total + stride) < limit)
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
    Graphics::GraphicsDriver *drv = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
    void *r = drv->LockBuffer(vertexStream, off, total, flag);
    vertexLockOffset = off;
    vertexLockStride = stride;
    return r;
}

// FUNCTION: 0x00A26700
void Renderer::GDynamicVertexStream::UnlockVertices()
{
    Graphics::GraphicsDriver *driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
    driver->UnlockBuffer(vertexStream);
}

// FUNCTION: 0x00A26720
void *Renderer::GDynamicVertexStream::LockIndices(int count)
{
    int n = count + count;
    if ((unsigned)n <= (unsigned)indexBufferSize && indexStream != 0)
    {
        indexBytesUsed += n;
        if (indexBytesUsed < 0x30000)
        {
            int off;
            int flag;
            indicesUploaded = 0;
            if ((unsigned)(indexBufferSize - indexWriteOffset) > (unsigned)n)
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
            void *r = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver())
                          ->LockBuffer(indexStream, off, n, flag);
            indexLockOffset = off;
            return r;
        }
    }
    return 0;
}

// FUNCTION: 0x00A267A0
void Renderer::GDynamicVertexStream::UnlockIndices()
{
    Graphics::GraphicsDriver *driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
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

// FUNCTION: 0x00A26810
void Renderer::GDynamicVertexStream::CopyIndexedTriangles(void *dest, int baseVertex, int stride, int firstIndex,
                                                          int triangleCount)
{
    const unsigned short *idx = sourceIndices + firstIndex;
    const char *base = static_cast<const char *>(sourceVertices) + baseVertex * stride;
    char *out = (char *)dest;
    switch (stride)
    {
    case 4:
        if (0 < triangleCount)
        {
            int *d = (int *)(out + 8);
            do
            {
                d[-2] = *reinterpret_cast<const int *>(base + (unsigned)*idx * 4);
                d[-1] = *reinterpret_cast<const int *>(base + (unsigned)idx[1] * 4);
                d[0] = *reinterpret_cast<const int *>(base + (unsigned)idx[2] * 4);
                idx = idx + 3;
                d = d + 3;
                triangleCount = triangleCount - 1;
            } while (triangleCount != 0);
        }
        break;
    case 8:
        if (0 < triangleCount)
        {
            int *d = (int *)(out + 8);
            do
            {
                d[-2] = *reinterpret_cast<const int *>(base + (unsigned)*idx * 8);
                d[-1] = *reinterpret_cast<const int *>(base + 4 + (unsigned)*idx * 8);
                idx = idx + 1;
                d[0] = *reinterpret_cast<const int *>(base + (unsigned)*idx * 8);
                d[1] = *reinterpret_cast<const int *>(base + 4 + (unsigned)*idx * 8);
                idx = idx + 1;
                d[2] = *reinterpret_cast<const int *>(base + (unsigned)*idx * 8);
                d[3] = *reinterpret_cast<const int *>(base + 4 + (unsigned)*idx * 8);
                idx = idx + 1;
                d = d + 6;
                triangleCount = triangleCount - 1;
            } while (triangleCount != 0);
        }
        break;
    case 0xc:
        if (0 < triangleCount)
        {
            int *d = (int *)(out + 8);
            do
            {
                d[-2] = *reinterpret_cast<const int *>(base + (unsigned)*idx * 0xc);
                d[-1] = *reinterpret_cast<const int *>(base + 4 + (unsigned)*idx * 0xc);
                d[0] = *reinterpret_cast<const int *>(base + 8 + (unsigned)*idx * 0xc);
                idx = idx + 1;
                d[1] = *reinterpret_cast<const int *>(base + (unsigned)*idx * 0xc);
                d[2] = *reinterpret_cast<const int *>(base + 4 + (unsigned)*idx * 0xc);
                d[3] = *reinterpret_cast<const int *>(base + 8 + (unsigned)*idx * 0xc);
                idx = idx + 1;
                d[4] = *reinterpret_cast<const int *>(base + (unsigned)*idx * 0xc);
                d[5] = *reinterpret_cast<const int *>(base + 4 + (unsigned)*idx * 0xc);
                d[6] = *reinterpret_cast<const int *>(base + 8 + (unsigned)*idx * 0xc);
                idx = idx + 1;
                d = d + 9;
                triangleCount = triangleCount - 1;
            } while (triangleCount != 0);
        }
        break;
    default:
        if (0 < triangleCount)
        {
            int count = triangleCount;
            do
            {
                memcpy(out, (unsigned)*idx * stride + base, stride);
                idx = idx + 1;
                memcpy(out, (unsigned)*idx * stride + base, stride);
                idx = idx + 1;
                memcpy(out, (unsigned)*idx * stride + base, stride);
                idx = idx + 1;
                out = out + stride * 3;
                count = count - 1;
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
bool Renderer::GDynamicVertexStream::PrepareIndexedPrimitive(void *drawParams)
{
    const int *params = static_cast<const int *>(drawParams);
    drawBaseVertex = params[0];
    drawMinIndex = params[1];
    drawNumVertices = params[2];
    drawStartIndex = params[3];
    drawTriangleCount = params[4];
    if (DAT_00C4BDE4 != 0 && cachedVertexData != 0 && cachedIndexStream != 0)
    {
        return true;
    }
    unsigned count = (unsigned)vertexCount;
    if (count < 0x20)
    {
        drawMode = 3;
        trianglesPerBatch = (int)((unsigned)vertexBufferSize / (unsigned)(vertexStride * 3));
        return true;
    }
    if (verticesUploaded == 0)
    {
        int stride = vertexStride;
        unsigned capacity = (unsigned)vertexBufferSize;
        if ((unsigned)(stride * count) > capacity)
        {
            drawMode = 3;
            trianglesPerBatch = (int)(capacity / (unsigned)(stride * 3));
            return true;
        }
        void *p = LockVertices(vertexCount, stride);
        if (p)
        {
            memcpy(p, sourceVertices, *(volatile int *)&vertexCount * vertexStride);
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
        if ((unsigned)(indexCount * 2) > (unsigned)indexBufferSize)
        {
            trianglesPerBatch = (int)((unsigned)indexBufferSize / 6u);
            drawMode = 2;
            return true;
        }
        void *p = LockIndices(indexCount);
        if (p == 0)
        {
            goto fail;
        }
        memcpy(p, sourceIndices, indexCount * 2);
        UnlockIndices();
        indicesUploaded = 1;
    }
    drawMode = 1;
    return true;
fail:
    drawMode = 0;
    return false;
}

static __forceinline int LimitBitmapVertices(int limit, int count)
{
    return count < limit ? count : limit;
}

// FUNCTION: 0x00A26BE0
void Renderer::GDynamicVertexStream::DrawIndexedPrimitive()
{
    // The generic batch header leaves the signatures of these slots unresolved.
    typedef void(__thiscall * SetBatchValue)(Graphics::Batch *, int);
    Graphics::Batch *batch = 0;
    int done;
    int n;
    if (DAT_00c4bde4 == 0 || cachedVertexData == 0 || cachedIndexStream == 0)
    {
        int mode = drawMode;
        if (mode == 1)
        {
            batch = indexedBatches[layoutIndex];
            batch->SetFirstVertex(drawBaseVertex);
            (*reinterpret_cast<SetBatchValue **>(batch))[10](batch, drawMinIndex);
            (*reinterpret_cast<SetBatchValue **>(batch))[8](batch, drawNumVertices);
            (*reinterpret_cast<SetBatchValue **>(batch))[6](batch,
                                                            (int)((unsigned)indexLockOffset >> 1) + drawStartIndex);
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
                    memcpy(p, (char *)sourceIndices + (drawStartIndex + done * 3) * 2, n * 6);
                    UnlockIndices();
                    batch->SetFirstVertex(drawBaseVertex);
                    (*reinterpret_cast<SetBatchValue **>(batch))[10](batch, drawMinIndex);
                    (*reinterpret_cast<SetBatchValue **>(batch))[8](batch, drawNumVertices);
                    (*reinterpret_cast<SetBatchValue **>(batch))[6](batch, (int)((unsigned)indexLockOffset >> 1));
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
        (*reinterpret_cast<SetBatchValue **>(batch))[10](batch, drawMinIndex);
        (*reinterpret_cast<SetBatchValue **>(batch))[8](batch, drawNumVertices);
        (*reinterpret_cast<SetBatchValue **>(batch))[6](batch, drawStartIndex);
        batch->SetElementCount(drawTriangleCount * 3);
        ((int *)cachedVertexData)[3] = layoutStrides[layoutIndex];
    }

    if (DAT_00c4bde4 == 0 || cachedVertexData == 0 || cachedIndexStream == 0)
    {
        Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
        drv->DrawBatch(batch, 1, vertexLockOffset, 0, 0);
    }
    else if (layoutStrides[layoutIndex] != 0 && 0 < drawNumVertices)
    {
        Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
        drv->DrawBatch(batch, 1, 0, cachedVertexData, reinterpret_cast<int>(cachedIndexStream));
        return;
    }
}

// FUNCTION: 0x00A26EC0
void Renderer::GDynamicVertexStream::DrawBitmaps(void *bitmapDescs, int start, int count)
{
    int n = 0;
    int k = 0;
    int i = 0;
    if (0 < count)
    {
        do
        {
            n = LimitBitmapVertices(0x480, (count - i) * 6);
            void *verts = LockVertices(n, 0x14);
            if (verts == 0)
            {
                return;
            }
            k = 0;
            if (0 < n)
            {
                float *s = (float *)bitmapDescs + (start + i) * 9 + 1;
                volatile float *o = (volatile float *)verts + 7;
                do
                {
                    if (i >= count)
                    {
                        break;
                    }
                    struct
                    {
                        float x, y, z;
                    } temp;
                    temp.x = s[0];
                    int t = *(int *)&s[7];
                    temp.y = s[3];
                    temp.z = s[4];
                    o[-7] = s[-1];
                    o[-6] = temp.x;
                    o[-5] = temp.y;
                    o[-4] = temp.z;
                    *(volatile int *)&o[-3] = t;

                    temp.z = s[0];
                    t = *(int *)&s[7];
                    temp.y = s[5];
                    temp.x = s[4];
                    float a4 = s[1];
                    o[-2] = a4;
                    o[-1] = temp.z;
                    o[0] = temp.y;
                    o[1] = temp.x;
                    *(volatile int *)&o[2] = t;

                    temp.z = s[2];
                    t = *(int *)&s[7];
                    temp.y = s[3];
                    temp.x = s[6];
                    o[3] = s[-1];
                    o[4] = temp.z;
                    o[5] = temp.y;
                    o[6] = temp.x;
                    *(volatile int *)&o[7] = t;

                    temp.z = s[2];
                    t = *(int *)&s[7];
                    temp.y = s[3];
                    temp.x = s[6];
                    o[8] = s[-1];
                    o[9] = temp.z;
                    o[10] = temp.y;
                    o[11] = temp.x;
                    *(volatile int *)&o[12] = t;

                    temp.z = s[0];
                    t = *(int *)&s[7];
                    temp.y = s[5];
                    temp.x = s[4];
                    o[13] = s[1];
                    o[14] = temp.z;
                    o[15] = temp.y;
                    o[16] = temp.x;
                    *(volatile int *)&o[17] = t;

                    t = *(int *)&s[7];
                    temp.z = s[2];
                    k = k + 6;
                    i = i + 1;
                    temp.y = s[5];
                    temp.x = s[6];
                    o[18] = s[1];
                    o[19] = temp.z;
                    o[20] = temp.y;
                    o[21] = temp.x;
                    *(volatile int *)&o[22] = t;
                    s = s + 9;
                    o = o + 30;
                } while (k < n);
            }
            UnlockVertices();
            if (k != 0)
            {
                Graphics::Batch *buf = primitiveBatches[1];
                buf->SetFirstVertex(0);
                buf->SetElementCount(k);
                Graphics::GraphicsDriver *drv = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
                drv->DrawBatch(buf, 1, vertexLockOffset, 0, 0);
            }
        } while (i < count);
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
    streams.GetOrDefault(0)->unk8 = 0;
    streams.GetOrDefault(0)->offset = 0;
    streams.GetOrDefault(0)->stream = vertexStream;

    GraphicsStructures::VertexElement elems[4];

    elems[0].offset = 0;
    elems[0].stream = 0;
    elems[0].type = 6;
    elems[0].usage = 0;
    elems[0].usageIndex = 0;
    elems[1].stream = -1;
    streams.GetOrDefault(0)->stride = 4;
    layoutStrides[0] = 4;
    ECBase::ECDynArray<VertexStreamEntry> empty(0);
    cachedIndexedBatches[0] = driver->CreateIndexedBatch(0, &empty, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    indexedBatches[0] = driver->CreateIndexedBatch(indexStream, &streams, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    primitiveBatches[0] = driver->CreateBatchWithPrimitive(&streams, 3, 0, 0, 0, reinterpret_cast<int>(elems), 1);
    lineStripBatch = driver->CreateBatchWithPrimitive(&streams, 1, 4, 0, 0, reinterpret_cast<int>(elems), 1);

    elems[0].offset = 0;
    elems[0].stream = 0;
    elems[0].type = 1;
    elems[0].usage = 0;
    elems[0].usageIndex = 0;
    elems[1].offset = 8;
    elems[1].stream = 0;
    elems[1].type = 1;
    elems[1].usage = 5;
    elems[1].usageIndex = 0;
    elems[2].offset = 16;
    elems[2].stream = 0;
    elems[2].type = 8;
    elems[2].usage = 10;
    elems[2].usageIndex = 0;
    elems[3].stream = -1;
    streams.GetOrDefault(0)->stride = 20;
    layoutStrides[1] = 20;
    primitiveBatches[1] = driver->CreateBatchWithPrimitive(&streams, 1, 0, 0, 0, reinterpret_cast<int>(elems), 1);
    cachedIndexedBatches[1] = 0;
    indexedBatches[1] = 0;

    elems[0].offset = 0;
    elems[0].stream = 0;
    elems[0].type = 6;
    elems[0].usage = 0;
    elems[0].usageIndex = 0;
    elems[1].offset = 4;
    elems[1].stream = 0;
    elems[1].type = 8;
    elems[1].usage = 10;
    elems[1].usageIndex = 0;
    elems[2].stream = -1;
    streams.GetOrDefault(0)->stride = 8;
    layoutStrides[2] = 8;
    cachedIndexedBatches[2] = driver->CreateIndexedBatch(0, &empty, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    indexedBatches[2] = driver->CreateIndexedBatch(indexStream, &streams, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    primitiveBatches[2] = driver->CreateBatchWithPrimitive(&streams, 3, 0, 0, 0, reinterpret_cast<int>(elems), 1);

    elems[0].offset = 0;
    elems[0].stream = 0;
    elems[0].type = 6;
    elems[0].usage = 0;
    elems[0].usageIndex = 0;
    elems[1].offset = 4;
    elems[1].stream = 0;
    elems[1].type = 8;
    elems[1].usage = 10;
    elems[1].usageIndex = 0;
    elems[2].offset = 8;
    elems[2].stream = 0;
    elems[2].type = 8;
    elems[2].usage = 5;
    elems[2].usageIndex = 0;
    elems[3].stream = -1;
    streams.GetOrDefault(0)->stride = 12;
    layoutStrides[3] = 12;
    cachedIndexedBatches[3] = driver->CreateIndexedBatch(0, &empty, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    indexedBatches[3] = driver->CreateIndexedBatch(indexStream, &streams, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    primitiveBatches[3] = driver->CreateBatchWithPrimitive(&streams, 3, 0, 0, 0, reinterpret_cast<int>(elems), 1);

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
