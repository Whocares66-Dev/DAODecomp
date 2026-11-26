#include "GraphicsStructures/SplatObjectVertexPool.h"
#include <map>
#include <xtree>
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <xmemory>
#include "GraphicsStructures/VertexPool.h"  // verified class header (tools/adopt.py)

// From src/Rendering/0x00562640_GraphicsStructures_SplatObjectVertexPool_Unlock.cpp
// FUNCTION: 0x00562640
bool GraphicsStructures::SplatObjectVertexPool::Unlock()
{
    if (unk30 != 0) {
        D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver* dev = mgr->GetCurrentDriver();
        dev->UnlockBuffer((void*)unk24);
        unk30 = 0;
        return true;
    }
    return false;
}

// From src/Rendering/0x00562680_GraphicsStructures_SplatObjectVertexPool_GetFirstVertex.cpp
// FUNCTION: 0x00562680
unsigned int GraphicsStructures::SplatObjectVertexPool::GetFirstVertex()
{
    return unk44 * unk34;
}

// From src/Rendering/0x00562690_GraphicsStructures_SplatObjectVertexPool_GetVertexCount.cpp
// FUNCTION: 0x00562690
unsigned int GraphicsStructures::SplatObjectVertexPool::GetVertexCount()
{
    return unk40 * unk34;
}

// From src/Rendering/0x005626A0_GraphicsStructures_SplatObjectVertexPool_GetFirstIndex.cpp
// FUNCTION: 0x005626A0
unsigned int GraphicsStructures::SplatObjectVertexPool::GetFirstIndex()
{
    return unk44 * unk38;
}

// From src/Rendering/0x005626B0_GraphicsStructures_SplatObjectVertexPool_GetIndexCount.cpp
// FUNCTION: 0x005626B0
unsigned int GraphicsStructures::SplatObjectVertexPool::GetIndexCount()
{
    return unk40 * unk38;
}

// From src/Rendering/0x00562AA0_GraphicsStructures_SplatObjectVertexPool_SplatObjectVertexPool.cpp
// FUNCTION: 0x00562AA0
GraphicsStructures::SplatObjectVertexPool::~SplatObjectVertexPool()
{
    delete[] unk64;
}
