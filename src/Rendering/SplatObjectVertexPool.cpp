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
    return unk44 * unk34;
}

// From
// src/Rendering/0x00562690_GraphicsStructures_SplatObjectVertexPool_GetVertexCount.cpp
// FUNCTION: 0x00562690
unsigned int GraphicsStructures::SplatObjectVertexPool::GetVertexCount()
{
    return unk40 * unk34;
}

// From
// src/Rendering/0x005626A0_GraphicsStructures_SplatObjectVertexPool_GetFirstIndex.cpp
// FUNCTION: 0x005626A0
unsigned int GraphicsStructures::SplatObjectVertexPool::GetFirstIndex()
{
    return unk44 * unk38;
}

// From
// src/Rendering/0x005626B0_GraphicsStructures_SplatObjectVertexPool_GetIndexCount.cpp
// FUNCTION: 0x005626B0
unsigned int GraphicsStructures::SplatObjectVertexPool::GetIndexCount()
{
    return unk40 * unk38;
}

// From
// src/Rendering/0x00562AA0_GraphicsStructures_SplatObjectVertexPool_SplatObjectVertexPool.cpp
// FUNCTION: 0x00562AA0
GraphicsStructures::SplatObjectVertexPool::~SplatObjectVertexPool()
{
    delete[] unk64;
}

// FUNCTION: 0x00562B40
void *GraphicsStructures::SplatObjectVertexPool::AllocateSlot(unsigned int *outId)
{
    if (unk3C <= unk40)
    {
        *outId = 0;
        return 0;
    }
    unsigned int stride = unk34 * unk2C;
    if (unk48 >= unk3C)
    {
        unsigned int key;
        struct
        {
            SplatSlotMap::const_iterator iter;
            bool valid;
        } it;
        SplatSlotMap *map = &unk4C;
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
                *b = reinterpret_cast<void *>(reinterpret_cast<unsigned int>(*a) - unk44);
                if (!c)
                    break;
                ++it.iter;
                if (it.iter == map->end())
                    break;
                valid = it.valid;
            } while (valid);
        }
        memmove(unk64, unk64 + unk44 * stride, unk40 * stride);
        unk44 = 0;
        unk48 = unk40;
    }
    void *base = unk64 + unk48 * stride;
    unsigned &id = reinterpret_cast<unsigned &>(unk60);
    void *&slot = unk4C[id];
    slot = reinterpret_cast<void *>(unk48);
    *outId = id;
    ++id;
    unk40 = unk40 + 1;
    unk48 = unk48 + 1;
    return base;
}

// FUNCTION: 0x00562C90
void GraphicsStructures::SplatObjectVertexPool::SetSlotColor(unsigned int id, unsigned int argb, float frame)
{
    if (!unk30)
        return;

    void *&slot = unk4C[id];
    unsigned int bytes = unk2C * unk34;
    unsigned int offset = (unsigned int)slot * bytes;
    unsigned char *dst = (unsigned char *)unk30 + offset;
    memcpy(dst, unk64 + offset, bytes);

    float red = (float)((argb >> 16) & 0xFF);
    float green = (float)((argb >> 8) & 0xFF);
    float blue = (float)(argb & 0xFF);
    float alpha = (float)(argb >> 24);

    SplatVertex *verts = (SplatVertex *)dst;
    for (unsigned int i = 0; i < unk34; ++i)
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
    unk4C[id];
    unk44 = unk44 + 1;
    unk40 = unk40 - 1;
    unk4C.erase(id);
}
