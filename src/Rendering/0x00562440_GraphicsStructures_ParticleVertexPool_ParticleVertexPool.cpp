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
    virtual void vf20(); virtual void vf21(); virtual void vf22();
    virtual void vf23(unsigned int a);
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

namespace GraphicsStructures {
class VertexPool {
public:
    virtual ~VertexPool();
    virtual void Lock() = 0;
    virtual void Unlock() = 0;
};

class ParticleVertexPool : public VertexPool {
public:
    virtual ~ParticleVertexPool();
    virtual void Lock();
    virtual void Unlock();

    char pad0[0x24 - 4];
    unsigned int unk24;
    unsigned int unk28;
    char pad1[0x34 - 0x2C];
    unsigned int quadsAsked;
    unsigned int sharePercent;
    unsigned int capacityQuads;
    unsigned int mostQuadsPerAllocation;
    unsigned int quadsGranted;
};
}

// FUNCTION: 0x00562440
GraphicsStructures::ParticleVertexPool::~ParticleVertexPool()
{
    D3DDevice* dev = D3DDriver::D3DGraphicsDriverManager::Get()->unk1C();
    dev->vf23(unk24);
    dev->vf23(unk28);
    unk24 = 0;
    unk28 = 0;
}
