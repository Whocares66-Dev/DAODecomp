namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    int pad[2];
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
