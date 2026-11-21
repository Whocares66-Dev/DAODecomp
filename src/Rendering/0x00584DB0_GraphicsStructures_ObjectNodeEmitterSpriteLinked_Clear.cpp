#include "GraphicsStructures/PhysicsSpriteParticle.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {



template<class T> class Array {
public:
    int pad0[8];
    T* operator[](unsigned int index);
};

class ObjectNodeEmitterSpriteLinked {
public:
    void Clear();
    unsigned int NextRingIndex(unsigned int index);
private:
    char pad0[0x500];
    Array<PhysicsSpriteParticle> particles;
    unsigned int unk520;
    unsigned int unk524;
};

}

// FUNCTION: 0x00584DB0
void GraphicsStructures::ObjectNodeEmitterSpriteLinked::Clear()
{
    unsigned int index = unk520;
    if (index != unk524) {
        do {
            particles.operator[](index)->ReleasePhysicsActor();
            index = NextRingIndex(index);
        } while (index != unk524);
    }
    unk520 = 0;
    unk524 = 0;
}
