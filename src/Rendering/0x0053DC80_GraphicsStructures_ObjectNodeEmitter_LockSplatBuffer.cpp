// Candidate for 0x0053DC80 GraphicsStructures::ObjectNodeEmitter::LockSplatBuffer.

#include "GraphicsStructures/SplatObject.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/ParticleVertexPool.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {

class SplatObjectVertexPool : public VertexPool {
public:
    virtual ~SplatObjectVertexPool();
    virtual void Lock();
    virtual bool Unlock();
};

class ObjectNodeEmitter {
public:
    int pad0[0x4d8 / 4];
    SplatObject* splatObject;
    void LockSplatBuffer();
};

}

// FUNCTION: 0x0053DC80
void GraphicsStructures::ObjectNodeEmitter::LockSplatBuffer()
{
    return splatObject->vertexPool->Lock();
}
