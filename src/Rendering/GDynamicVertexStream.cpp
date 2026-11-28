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
    unk98 = 0;
    unk9C = 0;
    unkA0 = 0;
    unkA4 = 0;
    unkA8 = 0;
    unk8 = 0;
    unk0C = 0;
    unk10 = 0;
    unk18 = 0;
    unk1C = 0;
    unk80 = 0;
    unk84 = 0;
    unk88 = 0;
    unk89 = 0;
    unk8C = 0;
    unk90 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
    unk0 = 0;
    unk4 = 0;
}

// FUNCTION: 0x00A26590
void Renderer::GDynamicVertexStream::ResetSizes()
{
    unk78 = 0;
    unk7C = 0;
    unkAC = 0;
    unkB0 = 0;
}

// FUNCTION: 0x00A265B0
void Renderer::GDynamicVertexStream::SetVertexData(void *vertices, int count, int format)
{
    unk8 = vertices;
    unk18 = count;
    unk10 = format;
    unk88 = 0;
    unk14 = 4;
    switch (format)
    {
    case 0:
        unk14 = 0;
        break;
    case 3:
        unk14 = 8;
        break;
    case 4:
        unk14 = 0xc;
        break;
    }
}

// FUNCTION: 0x00A26600
void Renderer::GDynamicVertexStream::SetIndexData(void *indices, int count)
{
    unk0C = static_cast<const unsigned short *>(indices);
    unk1C = count;
    unk89 = 0;
}

// FUNCTION: 0x00A26620
void Renderer::GDynamicVertexStream::DrawLineStrip(int lineCount)
{
    unk54->SetFirstVertex(0);
    unk54->SetElementCount(lineCount + 1);
    Graphics::GraphicsDriver *drv = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
    drv->DrawBatch(unk54, 1, unk8C, 0, 0);
}

// FUNCTION: 0x00A26670
void *Renderer::GDynamicVertexStream::LockVertices(volatile int count, int stride)
{
    unsigned limit = unk78;
    unsigned total = stride * count;
    if (total > limit || unk24 == 0)
    {
        return 0;
    }
    unk0 += total;
    if (unk0 >= 0xc0000)
    {
        return 0;
    }
    unsigned off = unk84;
    unk88 = 0;
    int flag;
    if ((unsigned)(off + total + stride) < limit)
    {
        unk84 += total;
        flag = 0x10;
    }
    else
    {
        off = 0;
        unk84 = total;
        flag = 1;
    }
    Graphics::GraphicsDriver *drv = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
    void *r = drv->LockBuffer(unk24, off, total, flag);
    unk8C = off;
    unk94 = stride;
    return r;
}

// FUNCTION: 0x00A26700
void Renderer::GDynamicVertexStream::UnlockVertices()
{
    Graphics::GraphicsDriver *driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
    driver->UnlockBuffer(unk24);
}

// FUNCTION: 0x00A26720
void *Renderer::GDynamicVertexStream::LockIndices(int count)
{
    int n = count + count;
    if ((unsigned)n <= (unsigned)unk7C && unk28 != 0)
    {
        unk4 += n;
        if (unk4 < 0x30000)
        {
            int off;
            int flag;
            unk89 = 0;
            if ((unsigned)(unk7C - unk80) > (unsigned)n)
            {
                off = unk80;
                unk80 = off + n;
                flag = 0x10;
            }
            else
            {
                off = 0;
                unk80 = n;
                flag = 1;
            }
            void *r =
                static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver())->LockBuffer(unk28, off, n, flag);
            unk90 = off;
            return r;
        }
    }
    return 0;
}

// FUNCTION: 0x00A267A0
void Renderer::GDynamicVertexStream::UnlockIndices()
{
    Graphics::GraphicsDriver *driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
    driver->UnlockBuffer(unk28);
}

// FUNCTION: 0x00A267C0
bool Renderer::GDynamicVertexStream::UploadVertexRange(int firstVertex, int count)
{
    void *dst = LockVertices(count, unk14);
    if (dst == 0)
    {
        return false;
    }
    memcpy(dst, static_cast<const char *>(unk8) + unk14 * firstVertex, unk14 * count);
    UnlockVertices();
    return true;
}

// FUNCTION: 0x00A26810
void Renderer::GDynamicVertexStream::CopyIndexedTriangles(void *dest, int baseVertex, int stride, int firstIndex,
                                                          int triangleCount)
{
    const unsigned short *idx = unk0C + firstIndex;
    const char *base = static_cast<const char *>(unk8) + baseVertex * stride;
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
        Graphics::GetSubmitDriver()->DestroyBatch(unk68[i]);
        Graphics::GetSubmitDriver()->DestroyBatch(unk34[i]);
        Graphics::GetSubmitDriver()->DestroyBatch(unk44[i]);
    }
    Graphics::GetSubmitDriver()->DestroyBatch(unk54);
    Graphics::GetSubmitDriver()->DestroyStream(unk24);
    Graphics::GetSubmitDriver()->DestroyStream(unk28);
}

// FUNCTION: 0x00A26A70
bool Renderer::GDynamicVertexStream::PrepareIndexedPrimitive(void *drawParams)
{
    const int *params = static_cast<const int *>(drawParams);
    unk98 = params[0];
    unk9C = params[1];
    unkA0 = params[2];
    unkA4 = params[3];
    unkA8 = params[4];
    if (DAT_00C4BDE4 != 0 && unk2C != 0 && unk30 != 0)
    {
        return true;
    }
    unsigned count = (unsigned)unk18;
    if (count < 0x20)
    {
        unkAC = 3;
        unkB0 = (int)((unsigned)unk78 / (unsigned)(unk14 * 3));
        return true;
    }
    if (unk88 == 0)
    {
        int stride = unk14;
        unsigned capacity = (unsigned)unk78;
        if ((unsigned)(stride * count) > capacity)
        {
            unkAC = 3;
            unkB0 = (int)(capacity / (unsigned)(stride * 3));
            return true;
        }
        void *p = LockVertices(unk18, stride);
        if (p)
        {
            memcpy(p, unk8, *(volatile int *)&unk18 * unk14);
            UnlockVertices();
            unk88 = 1;
        }
        else
        {
            unkAC = 0;
            return false;
        }
    }
    if (unk89 == 0)
    {
        if ((unsigned)(unk1C * 2) > (unsigned)unk7C)
        {
            unkB0 = (int)((unsigned)unk7C / 6u);
            unkAC = 2;
            return true;
        }
        void *p = LockIndices(unk1C);
        if (p == 0)
        {
            goto fail;
        }
        memcpy(p, unk0C, unk1C * 2);
        UnlockIndices();
        unk89 = 1;
    }
    unkAC = 1;
    return true;
fail:
    unkAC = 0;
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
    if (DAT_00c4bde4 == 0 || unk2C == 0 || unk30 == 0)
    {
        int mode = unkAC;
        if (mode == 1)
        {
            batch = unk34[unk20];
            batch->SetFirstVertex(unk98);
            (*reinterpret_cast<SetBatchValue **>(batch))[10](batch, unk9C);
            (*reinterpret_cast<SetBatchValue **>(batch))[8](batch, unkA0);
            (*reinterpret_cast<SetBatchValue **>(batch))[6](batch, (int)((unsigned)unk90 >> 1) + unkA4);
            batch->SetElementCount(unkA8 * 3);
        }
        else if (mode == 3)
        {
            batch = unk44[unk20];
            done = 0;
            int total = unkA8;
            if (0 < total)
            {
                do
                {
                    int limit = unkB0;
                    n = Limit(total - done, limit);
                    void *p = LockVertices(n * 3, unk14);
                    if (p == 0)
                    {
                        return;
                    }
                    CopyIndexedTriangles(p, unk98, unk14, done * 3 + unkA4, n);
                    UnlockVertices();
                    batch->SetFirstVertex(0);
                    batch->SetElementCount(n * 3);
                    total = unkA8;
                    done += n;
                } while (done < total);
            }
        }
        else if (mode == 2)
        {
            batch = unk34[unk20];
            int total = unkA8;
            done = 0;
            if (0 < total)
            {
                do
                {
                    n = Limit(total - done, unkB0);
                    void *p = LockIndices(n * 3);
                    if (p == 0)
                    {
                        return;
                    }
                    memcpy(p, (char *)unk0C + (unkA4 + done * 3) * 2, n * 6);
                    UnlockIndices();
                    batch->SetFirstVertex(unk98);
                    (*reinterpret_cast<SetBatchValue **>(batch))[10](batch, unk9C);
                    (*reinterpret_cast<SetBatchValue **>(batch))[8](batch, unkA0);
                    (*reinterpret_cast<SetBatchValue **>(batch))[6](batch, (int)((unsigned)unk90 >> 1));
                    batch->SetElementCount(n * 3);
                    total = unkA8;
                    done += n;
                } while (done < total);
            }
        }
    }
    else
    {
        batch = unk68[unk20];
        batch->SetFirstVertex(unk98);
        (*reinterpret_cast<SetBatchValue **>(batch))[10](batch, unk9C);
        (*reinterpret_cast<SetBatchValue **>(batch))[8](batch, unkA0);
        (*reinterpret_cast<SetBatchValue **>(batch))[6](batch, unkA4);
        batch->SetElementCount(unkA8 * 3);
        ((int *)unk2C)[3] = unk58[unk20];
    }

    if (DAT_00c4bde4 == 0 || unk2C == 0 || unk30 == 0)
    {
        Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
        drv->DrawBatch(batch, 1, unk8C, 0, 0);
    }
    else if (unk58[unk20] != 0 && 0 < unkA0)
    {
        Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
        drv->DrawBatch(batch, 1, 0, unk2C, reinterpret_cast<int>(unk30));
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
                Graphics::Batch *buf = unk44[1];
                buf->SetFirstVertex(0);
                buf->SetElementCount(k);
                Graphics::GraphicsDriver *drv = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
                drv->DrawBatch(buf, 1, unk8C, 0, 0);
            }
        } while (i < count);
    }
}

// FUNCTION: 0x00A270E0
bool Renderer::GDynamicVertexStream::Initialize()
{
    unk78 = 0xc0000;
    unk7C = 0x30000;
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();

    unk24 = driver->CreateVertexStream(0, unk78, 3, 1, 0, 0);
    unk28 = driver->CreateIndexStream(0, unk7C, 3, 0);
    ECBase::ECDynArray<VertexStreamEntry> streams(0);
    streams.resize(1);
    streams.GetOrDefault(0)->unk8 = 0;
    streams.GetOrDefault(0)->offset = 0;
    streams.GetOrDefault(0)->stream = unk24;

    GraphicsStructures::VertexElement elems[4];

    elems[0].unk4 = 0;
    elems[0].stream = 0;
    elems[0].unk8 = 6;
    elems[0].usage = 0;
    elems[0].usageIndex = 0;
    elems[1].stream = -1;
    streams.GetOrDefault(0)->stride = 4;
    unk58[0] = 4;
    ECBase::ECDynArray<VertexStreamEntry> empty(0);
    unk68[0] = driver->CreateIndexedBatch(0, &empty, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    unk34[0] = driver->CreateIndexedBatch(unk28, &streams, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    unk44[0] = driver->CreateBatchWithPrimitive(&streams, 3, 0, 0, 0, reinterpret_cast<int>(elems), 1);
    unk54 = driver->CreateBatchWithPrimitive(&streams, 1, 4, 0, 0, reinterpret_cast<int>(elems), 1);

    elems[0].unk4 = 0;
    elems[0].stream = 0;
    elems[0].unk8 = 1;
    elems[0].usage = 0;
    elems[0].usageIndex = 0;
    elems[1].unk4 = 8;
    elems[1].stream = 0;
    elems[1].unk8 = 1;
    elems[1].usage = 5;
    elems[1].usageIndex = 0;
    elems[2].unk4 = 16;
    elems[2].stream = 0;
    elems[2].unk8 = 8;
    elems[2].usage = 10;
    elems[2].usageIndex = 0;
    elems[3].stream = -1;
    streams.GetOrDefault(0)->stride = 20;
    unk58[1] = 20;
    unk44[1] = driver->CreateBatchWithPrimitive(&streams, 1, 0, 0, 0, reinterpret_cast<int>(elems), 1);
    unk68[1] = 0;
    unk34[1] = 0;

    elems[0].unk4 = 0;
    elems[0].stream = 0;
    elems[0].unk8 = 6;
    elems[0].usage = 0;
    elems[0].usageIndex = 0;
    elems[1].unk4 = 4;
    elems[1].stream = 0;
    elems[1].unk8 = 8;
    elems[1].usage = 10;
    elems[1].usageIndex = 0;
    elems[2].stream = -1;
    streams.GetOrDefault(0)->stride = 8;
    unk58[2] = 8;
    unk68[2] = driver->CreateIndexedBatch(0, &empty, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    unk34[2] = driver->CreateIndexedBatch(unk28, &streams, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    unk44[2] = driver->CreateBatchWithPrimitive(&streams, 3, 0, 0, 0, reinterpret_cast<int>(elems), 1);

    elems[0].unk4 = 0;
    elems[0].stream = 0;
    elems[0].unk8 = 6;
    elems[0].usage = 0;
    elems[0].usageIndex = 0;
    elems[1].unk4 = 4;
    elems[1].stream = 0;
    elems[1].unk8 = 8;
    elems[1].usage = 10;
    elems[1].usageIndex = 0;
    elems[2].unk4 = 8;
    elems[2].stream = 0;
    elems[2].unk8 = 8;
    elems[2].usage = 5;
    elems[2].usageIndex = 0;
    elems[3].stream = -1;
    streams.GetOrDefault(0)->stride = 12;
    unk58[3] = 12;
    unk68[3] = driver->CreateIndexedBatch(0, &empty, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    unk34[3] = driver->CreateIndexedBatch(unk28, &streams, 3, 0, 0, 0, 0, elems, 128, 0, 1);
    unk44[3] = driver->CreateBatchWithPrimitive(&streams, 3, 0, 0, 0, reinterpret_cast<int>(elems), 1);

    unk80 = 0;
    unk84 = 0;
    unk88 = 0;
    unk89 = 0;
    unk8C = 0;
    unk90 = 0;
    unk94 = 0;
    unkAC = 0;
    unkB0 = 0;

    return true;
}
