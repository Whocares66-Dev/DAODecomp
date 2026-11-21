#include "GraphicsStructures/PhysicsSpriteParticle.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {

class PhysicsWorld {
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
    virtual void UnregisterBody(char* body);
};

class PhysicsFlags {
public:
    char pad0[0x130];
    unsigned char flags130;
};



template<class T>
class Array {
public:
    T* operator[](unsigned int index);
private:
    int pad0[8];
};

template<class T>
class ObjectNodeEmitterSpriteLinked {
public:
    void UnregisterPhysics(PhysicsWorld* physicsWorld);
    unsigned int NextRingIndex(unsigned int index);
private:
    char pad0[0x154];
    char* unk154;
    char pad1[0x310 - 0x158];
    PhysicsFlags* unk310;
    char pad2[0x500 - 0x314];
    Array<PhysicsSpriteParticle> particles;
    unsigned int unk520;
    unsigned int unk524;
};

}

// FUNCTION: 0x00584D40
template<class T>
void GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>::UnregisterPhysics(PhysicsWorld* physicsWorld)
{
    if (unk310->flags130 & 1) {
        physicsWorld->UnregisterBody(unk154 + 0x160);
        unsigned int index = unk520;
        if (index != unk524) {
            do {
                particles[index]->ReleasePhysicsActor();
                index = NextRingIndex(index);
            } while (index != unk524);
        }
    }
}

template class GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>;
