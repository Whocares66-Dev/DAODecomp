#pragma once

namespace GraphicsStructures {
class VertexPool {
public:
    VertexPool();
    virtual ~VertexPool();
    virtual void Lock() = 0;
    virtual bool Unlock() = 0;
};

class ParticleVertexPool : public VertexPool {
public:
    ParticleVertexPool(unsigned int stride, unsigned int capacityQuads, unsigned int mostPerAllocation);
    virtual ~ParticleVertexPool();
    virtual void Lock();
    virtual bool Unlock();
    void Reset();
    void* Allocate(unsigned int* quads, unsigned int* baseVertex);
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
