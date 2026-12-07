// The original translation unit of the object 0x00562640..0x00562E00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/SplatObjectVertexPool.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include <map>
#include <xtree>
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <xmemory>
#include "GraphicsStructures/VertexPool.h"
#include "dao_x87.h"
#include <string.h>

typedef std::map<unsigned int, void *> SplatSlotMap;

typedef SplatSlotMap::_Mybase SplatSlotTree;

struct SplatVertex
{
    float position[3];
    float u, v, u2, v2;
    unsigned int color;
};

// From
// src/Rendering/0x00562640_GraphicsStructures_SplatObjectVertexPool_Unlock.cpp
// FUNCTION: 0x00562640
bool GraphicsStructures::SplatObjectVertexPool::Unlock()
{
    if (lockedVertices != 0)
    {
        D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
        dev->UnlockBuffer(vertexBuffer);
        lockedVertices = 0;
        return true;
    }
    return false;
}

// From
// src/Rendering/0x00562680_GraphicsStructures_SplatObjectVertexPool_GetFirstVertex.cpp
// FUNCTION: 0x00562680
unsigned int GraphicsStructures::SplatObjectVertexPool::GetFirstVertex()
{
    return firstSlot * verticesPerSlot;
}

// From
// src/Rendering/0x00562690_GraphicsStructures_SplatObjectVertexPool_GetVertexCount.cpp
// FUNCTION: 0x00562690
unsigned int GraphicsStructures::SplatObjectVertexPool::GetVertexCount()
{
    return usedSlotCount * verticesPerSlot;
}

// From
// src/Rendering/0x005626A0_GraphicsStructures_SplatObjectVertexPool_GetFirstIndex.cpp
// FUNCTION: 0x005626A0
unsigned int GraphicsStructures::SplatObjectVertexPool::GetFirstIndex()
{
    return firstSlot * indicesPerSlot;
}

// From
// src/Rendering/0x005626B0_GraphicsStructures_SplatObjectVertexPool_GetIndexCount.cpp
// FUNCTION: 0x005626B0
unsigned int GraphicsStructures::SplatObjectVertexPool::GetIndexCount()
{
    return usedSlotCount * indicesPerSlot;
}

static inline unsigned short GridIndex(unsigned row, unsigned column, unsigned rowOffset, unsigned columnOffset)
{
    return (unsigned short)row + rowOffset + (unsigned short)column + columnOffset;
}

// FUNCTION: 0x00562760
GraphicsStructures::SplatObjectVertexPool::SplatObjectVertexPool(unsigned int columns, unsigned int rows,
                                                                 unsigned int slots)
{
    unsigned capacity = (const volatile unsigned &)slots;
    slotCapacity = capacity;

    vertexStride = 0x20;
    Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    verticesPerSlot = columns * rows;
    indicesPerSlot = (rows - 1) * (columns - 1) * 6;
    lockedVertices = 0;
    unsigned int indexCapacity = indicesPerSlot * capacity * 2;
    unsigned short *indices = new unsigned short[indexCapacity];
    unsigned short *p = indices;
    for (unsigned s = 0; s < slots; s++)
    {
        unsigned base = verticesPerSlot * s;
        for (unsigned y = 0; y < rows - 1; y++)
        {
            for (unsigned x = 0; x < columns - 1; x++)
            {
                if ((x ^ y) & 1)
                {
                    p[0] = GridIndex(base, x, 0, 0);
                    p[1] = GridIndex(base, x, columns, 1);
                    p[2] = GridIndex(base, x, 0, 1);
                    p[3] = GridIndex(base, x, 0, 0);
                    p[4] = GridIndex(base, x, columns, 0);
                    p[5] = GridIndex(base, x, columns, 1);
                }
                else
                {
                    p[0] = GridIndex(base, x, 0, 0);
                    p[1] = GridIndex(base, x, columns, 0);
                    p[2] = GridIndex(base, x, 0, 1);
                    p[3] = GridIndex(base, x, 0, 1);
                    p[4] = GridIndex(base, x, columns, 0);
                    p[5] = GridIndex(base, x, columns, 1);
                }
                p += 6;
            }
            base += rows;
        }
    }
    unsigned total = verticesPerSlot * slots;
    sourceVertices = reinterpret_cast<unsigned char *>(new SplatVertex[total]);
    SplatVertex *v = reinterpret_cast<SplatVertex *>(sourceVertices);
    for (unsigned s = 0; s < slots; ++s)
    {
        for (unsigned y = 0; y < rows; y++)
        {
            float rowTexCoord = (float)y / (float)(rows - 1);
            for (unsigned x = 0; x < columns; x++)
            {
                v->u = (float)x / (float)(columns - 1);
                v->v = rowTexCoord;
                v->u2 = 0;
                v->v2 = 0;
                v->color = -1;
                ++v;
            }
        }
    }
    vertexBuffer = dev->CreateVertexStream(sourceVertices, vertexStride * total, 3, 1, false, false);
    indexBuffer = dev->CreateIndexStream(indices, indicesPerSlot * slots * 2, 2, 0);
    usedSlotCount = 0;
    firstSlot = 0;
    nextSlot = 0;
    nextSlotId = 0;
    delete[] indices;
}

// From
// src/Rendering/0x00562AA0_GraphicsStructures_SplatObjectVertexPool_SplatObjectVertexPool.cpp
// FUNCTION: 0x00562AA0
GraphicsStructures::SplatObjectVertexPool::~SplatObjectVertexPool()
{
    delete[] reinterpret_cast<SplatVertex *>(sourceVertices);
}

// FUNCTION: 0x00562B40
float *GraphicsStructures::SplatObjectVertexPool::AllocateSlot(unsigned int *outId)
{
    if (slotCapacity <= usedSlotCount)
    {
        *outId = 0;
        return 0;
    }
    unsigned int stride = verticesPerSlot * vertexStride;
    if (nextSlot >= slotCapacity)
    {
        unsigned int key;
        struct
        {
            SplatSlotMap::const_iterator iter;
            bool valid;
        } it;
        SplatSlotMap *map = &slotById.entries;
        if (!map->empty())
        {
            bool valid = true;
            it.iter = map->begin();
            it.valid = valid;
            do
            {
                bool c = valid;
                const unsigned int *p;
                if (c)
                {
                    p = &it.iter->first;
                }
                else
                    p = &slotById.key;
                key = *p;
                void **a = &(*map)[key];
                void **b = &(*map)[key];
                *b = reinterpret_cast<void *>(reinterpret_cast<unsigned int>(*a) - firstSlot);
                if (!c)
                    break;
                ++it.iter;
                if (it.iter == map->end())
                    break;
                valid = it.valid;
            } while (valid);
        }
        memmove(sourceVertices, sourceVertices + firstSlot * stride, usedSlotCount * stride);
        firstSlot = 0;
        nextSlot = usedSlotCount;
    }
    float *base = reinterpret_cast<float *>(sourceVertices + nextSlot * stride);
    unsigned &id = reinterpret_cast<unsigned &>(nextSlotId);
    void *&slot = slotById.entries[id];
    slot = reinterpret_cast<void *>(nextSlot);
    *outId = id;
    ++id;
    usedSlotCount = usedSlotCount + 1;
    nextSlot = nextSlot + 1;
    return base;
}

// FUNCTION: 0x00562C90
void GraphicsStructures::SplatObjectVertexPool::SetSlotColor(unsigned int id, unsigned int argb, float frame)
{
    if (!lockedVertices)
        return;

    void *&slot = slotById.entries[id];
    unsigned int bytes = vertexStride * verticesPerSlot;
    unsigned int offset = (unsigned int)slot * bytes;
    unsigned char *dst = (unsigned char *)lockedVertices + offset;
    memcpy(dst, sourceVertices + offset, bytes);

    float red = (float)((argb >> 16) & 0xFF);
    float green = (float)((argb >> 8) & 0xFF);
    float blue = (float)(argb & 0xFF);
    float alpha = (float)(argb >> 24);

    SplatVertex *verts = (SplatVertex *)dst;
    for (unsigned int i = 0; i < verticesPerSlot; ++i)
    {
        float scaledAlpha = verts[i].v2 * alpha;
        unsigned int a = (unsigned int)DAO_FloatToInt(scaledAlpha);
        unsigned int r = (unsigned int)DAO_FloatToInt(red);
        unsigned int g = (unsigned int)DAO_FloatToInt(green);
        unsigned int b = (unsigned int)DAO_FloatToInt(blue);
        verts[i].color = (((((a << 8) | (r & 0xFF)) << 8) | (g & 0xFF)) << 8) | (b & 0xFF);
        verts[i].u2 = frame;
    }
}

// FUNCTION: 0x00562DB0
void GraphicsStructures::SplatObjectVertexPool::ReleaseSlot(unsigned int id)
{
    slotById.entries[id];
    firstSlot = firstSlot + 1;
    usedSlotCount = usedSlotCount - 1;
    slotById.entries.erase(id);
}

// folded in the exe with GraphicsStructures::ParticleVertexPool::Lock (0x005624D0)
void GraphicsStructures::SplatObjectVertexPool::Lock()
{
    Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    lockedVertices = dev->LockBuffer(vertexBuffer, 0, 0, 1);
}
