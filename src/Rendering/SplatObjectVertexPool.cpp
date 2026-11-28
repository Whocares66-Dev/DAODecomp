#include "GraphicsStructures/SplatObjectVertexPool.h"
#include <map>
#include <xtree>
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <xmemory>
#include "GraphicsStructures/VertexPool.h"
#include "dao_x87.h"
#include <string.h>

typedef std::map<unsigned int, void *> SplatSlotMap;
typedef SplatSlotMap::_Mybase SplatSlotTree;
template <> SplatSlotTree::size_type SplatSlotTree::erase(const unsigned int &key);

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
    if (unk30 != 0)
    {
        D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
        dev->UnlockBuffer((void *)unk24);
        unk30 = 0;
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

// From
// src/Rendering/0x00562AA0_GraphicsStructures_SplatObjectVertexPool_SplatObjectVertexPool.cpp
// FUNCTION: 0x00562AA0
GraphicsStructures::SplatObjectVertexPool::~SplatObjectVertexPool()
{
    delete[] sourceVertices;
}

// FUNCTION: 0x00562B40
void *GraphicsStructures::SplatObjectVertexPool::AllocateSlot(unsigned int *outId)
{
    if (slotCapacity <= usedSlotCount)
    {
        *outId = 0;
        return 0;
    }
    unsigned int stride = verticesPerSlot * unk2C;
    if (nextSlot >= slotCapacity)
    {
        unsigned int key;
        struct
        {
            SplatSlotMap::const_iterator iter;
            bool valid;
        } it;
        SplatSlotMap *map = &slotById;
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
                    p = &unk58;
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
    void *base = sourceVertices + nextSlot * stride;
    unsigned &id = reinterpret_cast<unsigned &>(nextSlotId);
    void *&slot = slotById[id];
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
    if (!unk30)
        return;

    void *&slot = slotById[id];
    unsigned int bytes = unk2C * verticesPerSlot;
    unsigned int offset = (unsigned int)slot * bytes;
    unsigned char *dst = (unsigned char *)unk30 + offset;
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
    slotById[id];
    firstSlot = firstSlot + 1;
    usedSlotCount = usedSlotCount - 1;
    slotById.erase(id);
}
