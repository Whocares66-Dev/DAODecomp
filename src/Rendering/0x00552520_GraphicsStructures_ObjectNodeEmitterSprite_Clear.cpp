#include "GraphicsStructures/PhysicsSpriteParticle.h"  // verified class header (tools/adopt.py)
namespace ECBase {
struct Element80;
template<class T> class ECDynArray {
public:
    void* At(unsigned int i);
};
}

namespace GraphicsStructures {



class SplatObjectVertexPool {
public:
    void ReleaseSlot(unsigned int id);
};

template<class T> class Array {
public:
    void* operator[](unsigned int index);
    void SetSize(unsigned int n);
    int pad0;
    unsigned int size;
};

class SplatBatch {
public:
    int pad0[2];
    SplatObjectVertexPool* pool;
    Array<int> slots;
};

class ObjectNodeEmitterSprite {
public:
    void Clear();
private:
    char pad0[0x4d8];
    SplatBatch* batch;
    char pad1[0x500 - 0x4dc];
    Array<PhysicsSpriteParticle> particles;
};

}

// FUNCTION: 0x00552520
void GraphicsStructures::ObjectNodeEmitterSprite::Clear()
{
    unsigned int n = particles.size;
    for (unsigned int i = 0; i < n; ++i) {
        PhysicsSpriteParticle* p = (PhysicsSpriteParticle*)particles.operator[](i);
        p->ReleasePhysicsActor();
    }
    particles.SetSize(0);
    SplatBatch* b = batch;
    if (b != 0) {
        unsigned int m = b->slots.size;
        for (unsigned int i = 0; i < m; ++i) {
            SplatBatch* bb = batch;
            unsigned int id = *(unsigned int*)((char*)((ECBase::ECDynArray<int>*)&bb->slots)->At(i) + 0x40);
            bb->pool->ReleaseSlot(id);
        }
        batch->slots.SetSize(0);
    }
}
