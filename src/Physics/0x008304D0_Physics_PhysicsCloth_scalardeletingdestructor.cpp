namespace Physics {
class IPhysicsCloth {
public:
};

class PhysicsCloth : public Physics::IPhysicsCloth {
public:
    virtual ~PhysicsCloth();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    PhysicsCloth* ScalarDeletingDestructor(unsigned char flags);
};
}

// FUNCTION: 0x008304D0
Physics::PhysicsCloth* Physics::PhysicsCloth::ScalarDeletingDestructor(unsigned char flags)
{
    this->PhysicsCloth::~PhysicsCloth();
    if (flags & 1)
        operator delete(this);
    return this;
}
