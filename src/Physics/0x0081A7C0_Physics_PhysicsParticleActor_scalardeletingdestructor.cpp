void operator delete(void* p);

namespace Physics {
class IPhysicsActor {
public:
    virtual ~IPhysicsActor();
};

class PhysicsParticleActor : public Physics::IPhysicsActor {
public:
    virtual ~PhysicsParticleActor();
    PhysicsParticleActor* ScalarDeletingDestructor(unsigned int flags);
};
}

// FUNCTION: 0x0081A7C0
Physics::PhysicsParticleActor* Physics::PhysicsParticleActor::ScalarDeletingDestructor(unsigned int flags)
{
    this->PhysicsParticleActor::~PhysicsParticleActor();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
