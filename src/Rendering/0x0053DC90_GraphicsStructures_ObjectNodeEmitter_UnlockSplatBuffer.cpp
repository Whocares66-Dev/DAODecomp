// Candidate for 0x0053DC90 GraphicsStructures::ObjectNodeEmitter::UnlockSplatBuffer.

class SplatObjectVertexPool {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual bool Unlock();
};

class SplatObject {
public:
    int pad0[2];
    SplatObjectVertexPool* vertexPool;
};

namespace GraphicsStructures {

class ObjectNodeEmitter {
public:
    int pad0[0x4d8 / 4];
    SplatObject* splatObject;
    bool UnlockSplatBuffer();
};

}

// FUNCTION: 0x0053DC90
bool GraphicsStructures::ObjectNodeEmitter::UnlockSplatBuffer()
{
    return splatObject->vertexPool->Unlock();
}
