// The original translation unit of the object 0x00562250..0x00562640 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/Format.h"
#include "GraphicsStructures/VertexPool.h"
#include "Graphics/LockFlags.h"
#include "Graphics/ResourceUsage.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/VertexRenderStream.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "GraphicsStructures/ParticleVertexPool.h"
#include "Multithreading/ScopedLock.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"

GraphicsStructures::ParticleVertexPool *g_particleStandardVertexPool;

GraphicsStructures::ParticleVertexPool *g_particleTangentVertexPool;

// FUNCTION: 0x00562250
GraphicsStructures::VertexPool::VertexPool() : mutex(true, 0)
{
    vertexBuffer = 0;
    indexBuffer = 0;
    vertexStride = 0;
    lockedVertices = 0;
}

// FUNCTION: 0x00562280
GraphicsStructures::VertexPool::~VertexPool()
{
    Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
    if (vertexBuffer != 0)
        driver->DestroyStream(vertexBuffer);
    if (indexBuffer != 0)
        driver->DestroyStream(indexBuffer);
    vertexBuffer = 0;
    indexBuffer = 0;
}

// FUNCTION: 0x00562310
GraphicsStructures::ParticleVertexPool::ParticleVertexPool(unsigned int stride, unsigned int capacityQuads,
                                                           unsigned int mostPerAllocation)
{
    vertexStride = stride;
    this->capacityQuads = capacityQuads;
    this->mostQuadsPerAllocation = mostPerAllocation;
    unsigned int indexBytes = mostPerAllocation * 6 * sizeof(unsigned short);
    quadsAsked = 0;
    sharePercent = 100;
    // The allocation uses the byte count as the number of 16-bit elements.
    unsigned short *indices = new unsigned short[indexBytes];
    unsigned int vertex = 0;
    if (this->mostQuadsPerAllocation * 4 != 0)
    {
        unsigned short *quad = indices;
        do
        {
            unsigned short first = static_cast<unsigned short>(vertex);
            quad[1] = first + 1;
            quad[2] = first + 2;
            quad[3] = first + 2;
            quad[4] = first + 3;
            quad[0] = first;
            quad[5] = first;
            vertex += 4;
            quad += 6;
        } while (vertex < this->mostQuadsPerAllocation * 4);
    }
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    vertexBuffer = driver->CreateVertexStream(0, this->capacityQuads * this->vertexStride * 4,
                                              Graphics::UsageDynamic | Graphics::UsageWriteOnly, 1, 0, 0);
    indexBuffer = driver->CreateIndexStream(indices, indexBytes, Graphics::UsageWriteOnly, Graphics::IndexFormat16);
    lockedVertices = 0;
    ::operator delete(indices);
}

// FUNCTION: 0x00562440
GraphicsStructures::ParticleVertexPool::~ParticleVertexPool()
{
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    driver->DestroyStream(vertexBuffer);
    driver->DestroyStream(indexBuffer);
    vertexBuffer = 0;
    indexBuffer = 0;
}

// FUNCTION: 0x005624D0
void GraphicsStructures::ParticleVertexPool::Lock()
{
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    lockedVertices = driver->LockBuffer(vertexBuffer, 0, 0, Graphics::LockDiscard);
}

// FUNCTION: 0x00562500
bool GraphicsStructures::ParticleVertexPool::Unlock()
{
    if (lockedVertices != 0)
    {
        Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        driver->UnlockBuffer(vertexBuffer);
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

// FUNCTION: 0x00562560
void GraphicsStructures::ParticleVertexPool::Reset()
{
    quadsGranted = 0;
    quadsAsked = 0;
}

// FUNCTION: 0x00562570
void *GraphicsStructures::ParticleVertexPool::Allocate(unsigned int *quads, unsigned int *baseVertex)
{
    if (*quads <= mostQuadsPerAllocation)
    {
        Multithreading::ScopedLock lock(&mutex, true);
        quadsAsked += *quads;
        unsigned int allocation = (sharePercent * *quads) / 100;
        *quads = allocation;
        if (allocation < 1)
        {
            allocation = 1;
        }
        *quads = allocation;
        unsigned int granted = quadsGranted;
        if (granted + allocation > capacityQuads)
            return 0;
        void *vertices = static_cast<unsigned char *>(lockedVertices) + vertexStride * granted * 4;
        *baseVertex = granted * 4;
        quadsGranted = granted + allocation;
        return vertices;
    }
    return 0;
}

// FUNCTION: 0x005626C0 GraphicsStructures::VertexPool::`scalar deleting destructor'
// FUNCTION: 0x005626E0 GraphicsStructures::ParticleVertexPool::`scalar deleting destructor'
