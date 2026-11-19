// Candidate for 0x00562280 GraphicsStructures::VertexPool::~VertexPool.

namespace Multithreading {
class Mutex {
public:
    ~Mutex();
    int pad[8];
};
}

class SubmitDriver {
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

namespace Graphics {
void* GetSubmitDriver();
}

namespace GraphicsStructures {
class VertexPool {
public:
    virtual ~VertexPool();
    virtual void Lock() = 0;
    virtual void Unlock() = 0;
    VertexPool();
    Multithreading::Mutex mutex;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
};
}

// FUNCTION: 0x00562280
GraphicsStructures::VertexPool::~VertexPool()
{
    SubmitDriver* d = (SubmitDriver*)Graphics::GetSubmitDriver();
    if (unk24 != 0)
        d->vf5C(unk24);
    if (unk28 != 0)
        d->vf5C(unk28);
    unk24 = 0;
    unk28 = 0;
}
