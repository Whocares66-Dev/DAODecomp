// Candidate for 0x00562250 GraphicsStructures::VertexPool::VertexPool.

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    int pad[8];
};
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

// FUNCTION: 0x00562250
GraphicsStructures::VertexPool::VertexPool()
    : mutex(true, 0)
{
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
}
