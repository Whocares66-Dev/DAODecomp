void operator delete(void*);

namespace Physics {
class PhysicsActor {
public:
    virtual ~PhysicsActor();
    PhysicsActor* DeletingDestructor(unsigned char flags);
};
}

// FUNCTION: 0x008202E0
Physics::PhysicsActor* Physics::PhysicsActor::DeletingDestructor(unsigned char flags) {
    this->PhysicsActor::~PhysicsActor();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
