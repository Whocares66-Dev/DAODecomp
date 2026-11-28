#include "GraphicsStructures/ParticleVertexPool.h"
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)

#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"

extern GraphicsStructures::ParticleVertexPool *g_particleStandardVertexPool;
extern GraphicsStructures::ParticleVertexPool *g_particleTangentVertexPool;

namespace GraphicsStructures
{

// FUNCTION: 0x0054FEE0
void __cdecl CreateParticleVertexPools(void)
{
    g_particleStandardVertexPool = new ParticleVertexPool(0x20, 0x3fff, 0x100);
    g_particleTangentVertexPool = new ParticleVertexPool(0x44, 0x1388, 0x100);
}

// FUNCTION: 0x0054FFA0
void DestroyParticleVertexPools(void)
{
    if (g_particleStandardVertexPool != 0)
    {
        delete g_particleStandardVertexPool;
    }
    if (g_particleTangentVertexPool != 0)
    {
        delete g_particleTangentVertexPool;
    }
}

// FUNCTION: 0x0054FFD0
void LockParticleVertexPools(void)
{
    g_particleStandardVertexPool->Lock();
    g_particleTangentVertexPool->Lock();
}

// FUNCTION: 0x0054FFF0
void UnlockParticleVertexPools()
{
    g_particleStandardVertexPool->Unlock();
    g_particleTangentVertexPool->Unlock();
}

// FUNCTION: 0x00550010
void ResetParticleVertexPools()
{
    g_particleStandardVertexPool->Reset();
    g_particleTangentVertexPool->Reset();
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x00562310_GraphicsStructures_ParticleVertexPool_ParticleVertexPool.cpp
// FUNCTION: 0x00562310
GraphicsStructures::ParticleVertexPool::ParticleVertexPool(unsigned int stride, unsigned int capacityQuads,
                                                           unsigned int mostPerAllocation)
{
    unsigned short *p;
    unk2C = stride;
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
    unk24 =
        reinterpret_cast<unsigned int>(dev->CreateVertexStream(0, this->capacityQuads * this->unk2C * 4, 3, 1, 0, 0));
    unk28 = reinterpret_cast<unsigned int>(dev->CreateIndexStream(p, bytes, 2, 0));
    unk30 = 0;
    ::operator delete(p);
}

// From
// src/Rendering/0x00562440_GraphicsStructures_ParticleVertexPool_ParticleVertexPool.cpp
// FUNCTION: 0x00562440
GraphicsStructures::ParticleVertexPool::~ParticleVertexPool()
{
    Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    dev->DestroyStream(reinterpret_cast<Graphics::RenderStream *>(unk24));
    dev->DestroyStream(reinterpret_cast<Graphics::RenderStream *>(unk28));
    unk24 = 0;
    unk28 = 0;
}

// From src/Rendering/0x005624D0_GraphicsStructures_ParticleVertexPool_Lock.cpp
// FUNCTION: 0x005624D0
void GraphicsStructures::ParticleVertexPool::Lock()
{
    Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    unk30 = dev->LockBuffer(reinterpret_cast<void *>(unk24), 0, 0, 1);
}

// From
// src/Rendering/0x00562500_GraphicsStructures_ParticleVertexPool_Unlock.cpp
// FUNCTION: 0x00562500
bool GraphicsStructures::ParticleVertexPool::Unlock()
{
    if (unk30 != 0)
    {
        Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        dev->UnlockBuffer(reinterpret_cast<void *>(unk24));
        unsigned int quads = quadsAsked;
        unsigned int cap = capacityQuads;
        unk30 = 0;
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
            void *p = (char *)unk30 + unk2C * granted * 4;
            *baseVertex = granted * 4;
            quadsGranted = granted + n;
            return p;
        }
    }
    return 0;
}
