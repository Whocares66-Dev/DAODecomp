namespace GraphicsStructures {

class SpriteParticle {
public:
    int pad0[1];
};

class PhysicsSpriteParticle {
public:
    void ReleasePhysicsActor();
};

template<class T> class Array {
public:
    void* operator[](unsigned int index);
private:
    int pad0[8];
};

template<class T> class ObjectNodeEmitterSpriteLinked {
public:
    unsigned int NextRingIndex(unsigned int index);
    void RemoveOldestParticle(unsigned int index);
private:
    char pad0[0x500];
    Array<PhysicsSpriteParticle> particles;
    unsigned int ringIndex;
};

}

// FUNCTION: 0x00584F80
void GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::RemoveOldestParticle(unsigned int index)
{
    PhysicsSpriteParticle* p = (PhysicsSpriteParticle*)particles[index];
    p->ReleasePhysicsActor();
    ringIndex = ((ObjectNodeEmitterSpriteLinked<SpriteParticle>*)this)->NextRingIndex(ringIndex);
}
