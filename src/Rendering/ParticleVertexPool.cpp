#include "../../include/GraphicsStructures/ParticleVertexPool.h"

namespace D3DDriver {
class D3DGraphicsDriverManager;
}

class D3DDevice {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void* unk54(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    virtual void* unk58(void*, unsigned int, unsigned int, unsigned int);
    virtual void vf23(unsigned int);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void* unk86(int, int, int, int);
    virtual void unk87(unsigned int);
};

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6();
    virtual D3DDevice* unk1C();
    static D3DGraphicsDriverManager* Get();
};
}

void __cdecl operator_delete(void* p);

namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    int pad[2];
};
}

// From src/Rendering/0x00562310_GraphicsStructures_ParticleVertexPool_ParticleVertexPool.cpp
// FUNCTION: 0x00562310
GraphicsStructures::ParticleVertexPool::ParticleVertexPool(unsigned int stride, unsigned int capacityQuads, unsigned int mostPerAllocation)
{
    unsigned short* p;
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
    if (this->mostQuadsPerAllocation * 4 != 0) {
        unsigned short* psVar4 = p + 2;
        do {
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
    D3DDevice* dev = D3DDriver::D3DGraphicsDriverManager::Get()->unk1C();
    unk24 = (unsigned int)dev->unk54(0, this->capacityQuads * this->unk2C * 4, 3, 1, 0, 0);
    unk28 = (unsigned int)dev->unk58(p, bytes, 2, 0);
    unk30 = 0;
    operator_delete(p);
}

// From src/Rendering/0x00562440_GraphicsStructures_ParticleVertexPool_ParticleVertexPool.cpp
// FUNCTION: 0x00562440
GraphicsStructures::ParticleVertexPool::~ParticleVertexPool()
{
    D3DDevice* dev = D3DDriver::D3DGraphicsDriverManager::Get()->unk1C();
    dev->vf23(unk24);
    dev->vf23(unk28);
    unk24 = 0;
    unk28 = 0;
}

// From src/Rendering/0x005624D0_GraphicsStructures_ParticleVertexPool_Lock.cpp
// FUNCTION: 0x005624D0
void GraphicsStructures::ParticleVertexPool::Lock()
{
    D3DDevice* dev = D3DDriver::D3DGraphicsDriverManager::Get()->unk1C();
    unk30 = dev->unk86(unk24, 0, 0, 1);
}

// From src/Rendering/0x00562500_GraphicsStructures_ParticleVertexPool_Unlock.cpp
// FUNCTION: 0x00562500
bool GraphicsStructures::ParticleVertexPool::Unlock()
{
    if (unk30 != 0) {
        D3DDevice* dev = D3DDriver::D3DGraphicsDriverManager::Get()->unk1C();
        dev->unk87(unk24);
        unsigned int quads = quadsAsked;
        unsigned int cap = capacityQuads;
        unk30 = 0;
        if (quads <= cap) {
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

// From src/Rendering/0x00562570_GraphicsStructures_ParticleVertexPool_Allocate.cpp
// FUNCTION: 0x00562570
void* GraphicsStructures::ParticleVertexPool::Allocate(unsigned int* quads, unsigned int* baseVertex)
{
    if (*quads <= mostQuadsPerAllocation) {
        Multithreading::ScopedLock lock(&pad0, true);
        quadsAsked = quadsAsked + *quads;
        unsigned int n = (sharePercent * *quads) / 100;
        *quads = n;
        if (n < 1) {
            n = 1;
        }
        *quads = n;
        unsigned int granted = quadsGranted;
        if (granted + n > capacityQuads) {
        } else {
            void* p = (char*)unk30 + unk2C * granted * 4;
            *baseVertex = granted * 4;
            quadsGranted = granted + n;
            return p;
        }
    }
    return 0;
}
