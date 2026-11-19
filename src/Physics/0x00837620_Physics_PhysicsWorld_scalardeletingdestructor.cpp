void operator delete(void* p);

namespace Physics {
class IPhysicsWorld {
public:
};

class PhysicsWorld : public Physics::IPhysicsWorld {
public:
    virtual ~PhysicsWorld();
    PhysicsWorld* ScalarDeletingDestructor(unsigned char flags);
};
}

// FUNCTION: 0x00837620
Physics::PhysicsWorld* Physics::PhysicsWorld::ScalarDeletingDestructor(unsigned char flags)
{
    this->PhysicsWorld::~PhysicsWorld();
    if (flags & 1)
        operator delete(this);
    return this;
}
