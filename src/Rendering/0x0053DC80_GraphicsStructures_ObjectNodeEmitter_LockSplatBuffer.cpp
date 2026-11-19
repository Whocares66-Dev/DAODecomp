// Candidate for 0x0053DC80 GraphicsStructures::ObjectNodeEmitter::LockSplatBuffer.

namespace GraphicsStructures {

class ParticleVertexPool {
public:
    virtual void Release();
    virtual void* Lock();
};

class SplatObject {
public:
    int pad0[2];
    ParticleVertexPool* vertexPool;
};

class ObjectNodeEmitter {
public:
    int pad0[0x4d8 / 4];
    SplatObject* splatObject;
    void* LockSplatBuffer();
};

}

// FUNCTION: 0x0053DC80
void* GraphicsStructures::ObjectNodeEmitter::LockSplatBuffer()
{
    return splatObject->vertexPool->Lock();
}
