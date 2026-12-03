// The original translation unit of the object 0x00562250..0x00562640 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/VertexPool.h"
#include "Graphics/GraphicsDriver.h"

class SubmitDriver
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C(int handle);
};

#include "GraphicsStructures/ParticleVertexPool.h"
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)
#include "D3DDriver/D3DGraphicsDriverManager.h"

GraphicsStructures::ParticleVertexPool *g_particleStandardVertexPool;

GraphicsStructures::ParticleVertexPool *g_particleTangentVertexPool;

// From src/Rendering/0x00562250_GraphicsStructures_VertexPool_VertexPool.cpp
// FUNCTION: 0x00562250
GraphicsStructures::VertexPool::VertexPool() : mutex(true, 0)
{
    vertexBuffer = 0;
    indexBuffer = 0;
    vertexStride = 0;
    lockedVertices = 0;
}

// From src/Rendering/0x00562280_GraphicsStructures_VertexPool_VertexPool.cpp
// FUNCTION: 0x00562280
GraphicsStructures::VertexPool::~VertexPool()
{
    SubmitDriver *d = (SubmitDriver *)Graphics::GetSubmitDriver();
    if (vertexBuffer != 0)
        d->vf5C(vertexBuffer);
    if (indexBuffer != 0)
        d->vf5C(indexBuffer);
    vertexBuffer = 0;
    indexBuffer = 0;
}

// From
// src/Rendering/0x00562310_GraphicsStructures_ParticleVertexPool_ParticleVertexPool.cpp
// FUNCTION: 0x00562310
GraphicsStructures::ParticleVertexPool::ParticleVertexPool(unsigned int stride, unsigned int capacityQuads,
                                                           unsigned int mostPerAllocation)
{
    unsigned short *p;
    vertexStride = stride;
    unsigned int bytes = mostPerAllocation * 6;
    this->capacityQuads = capacityQuads;
    this->mostQuadsPerAllocation = mostPerAllocation;
    bytes = bytes * 2;
    unsigned int uVar7;
    quadsAsked = 0;
    sharePercent = 100;
    p = new unsigned short[bytes];
    uVar7 = 0;
    if (this->mostQuadsPerAllocation * 4 != 0)
    {
        unsigned short *psVar4 = p + 2;
        do
        {
            unsigned short sVar2 = (unsigned short)uVar7;
            psVar4[-1] = sVar2 + 1;
            psVar4[0] = sVar2 + 2;
            psVar4[1] = sVar2 + 2;
            psVar4[2] = sVar2 + 3;
            psVar4[-2] = sVar2;
            psVar4[3] = sVar2;
            uVar7 += 4;
            psVar4 += 6;
        } while (uVar7 < this->mostQuadsPerAllocation * 4);
    }
    Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    vertexBuffer = reinterpret_cast<unsigned int>(
        dev->CreateVertexStream(0, this->capacityQuads * this->vertexStride * 4, 3, 1, 0, 0));
    indexBuffer = reinterpret_cast<unsigned int>(dev->CreateIndexStream(p, bytes, 2, 0));
    lockedVertices = 0;
    ::operator delete(p);
}

// From
// src/Rendering/0x00562440_GraphicsStructures_ParticleVertexPool_ParticleVertexPool.cpp
// FUNCTION: 0x00562440
GraphicsStructures::ParticleVertexPool::~ParticleVertexPool()
{
    Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    dev->DestroyStream(reinterpret_cast<Graphics::RenderStream *>(vertexBuffer));
    dev->DestroyStream(reinterpret_cast<Graphics::RenderStream *>(indexBuffer));
    vertexBuffer = 0;
    indexBuffer = 0;
}

// From src/Rendering/0x005624D0_GraphicsStructures_ParticleVertexPool_Lock.cpp
// FUNCTION: 0x005624D0
void GraphicsStructures::ParticleVertexPool::Lock()
{
    Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    lockedVertices = dev->LockBuffer(reinterpret_cast<void *>(vertexBuffer), 0, 0, 1);
}

// From
// src/Rendering/0x00562500_GraphicsStructures_ParticleVertexPool_Unlock.cpp
// FUNCTION: 0x00562500
bool GraphicsStructures::ParticleVertexPool::Unlock()
{
    if (lockedVertices != 0)
    {
        Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        dev->UnlockBuffer(reinterpret_cast<void *>(vertexBuffer));
        unsigned int quads = quadsAsked;
        unsigned int cap = capacityQuads;
        lockedVertices = 0;
        if (quads <= cap)
        {
            sharePercent = 100;
            return true;
        }
        sharePercent = (cap * 100) / quads;
        return true;
    }
    return false;
}

// From src/Rendering/0x00562560_GraphicsStructures_ParticleVertexPool_Reset.cpp
// FUNCTION: 0x00562560
void GraphicsStructures::ParticleVertexPool::Reset()
{
    quadsGranted = 0;
    quadsAsked = 0;
}

// From
// src/Rendering/0x00562570_GraphicsStructures_ParticleVertexPool_Allocate.cpp
// FUNCTION: 0x00562570
void *GraphicsStructures::ParticleVertexPool::Allocate(unsigned int *quads, unsigned int *baseVertex)
{
    if (*quads <= mostQuadsPerAllocation)
    {
        Multithreading::ScopedLock lock(&mutex, true);
        quadsAsked = quadsAsked + *quads;
        unsigned int n = (sharePercent * *quads) / 100;
        *quads = n;
        if (n < 1)
        {
            n = 1;
        }
        *quads = n;
        unsigned int granted = quadsGranted;
        if (granted + n > capacityQuads)
        {
        }
        else
        {
            void *p = (char *)lockedVertices + vertexStride * granted * 4;
            *baseVertex = granted * 4;
            quadsGranted = granted + n;
            return p;
        }
    }
    return 0;
}
