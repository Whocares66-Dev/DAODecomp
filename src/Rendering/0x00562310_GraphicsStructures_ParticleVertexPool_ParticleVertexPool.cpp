namespace D3DDriver {
class D3DGraphicsDriverManager;
}

class D3DDevice {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20();
    virtual void* unk54(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e, unsigned int f);
    virtual void* unk58(void* p, unsigned int size, unsigned int c, unsigned int d);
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

namespace GraphicsStructures {
class VertexPool {
public:
    VertexPool();
    virtual ~VertexPool();
    virtual void Lock() = 0;
    virtual void Unlock() = 0;
};

class ParticleVertexPool : public VertexPool {
public:
    ParticleVertexPool(unsigned int stride, unsigned int capacityQuads, unsigned int mostPerAllocation);
    virtual ~ParticleVertexPool();
    virtual void Lock();
    virtual void Unlock();

    char pad0[0x24 - 4];
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    void* unk30;
    unsigned int quadsAsked;
    unsigned int sharePercent;
    unsigned int capacityQuads;
    unsigned int mostQuadsPerAllocation;
    unsigned int quadsGranted;
};
}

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
