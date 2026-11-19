namespace Physics {

class IPhysicsObject {
public:
};

class PhysicsObject : public IPhysicsObject {
public:
    int unk4;
    int unk8[0x28 / 4];
    virtual ~PhysicsObject();
    PhysicsObject* ScalarDeletingDestructor(unsigned char flags);
};

// FUNCTION: 0x0082B970
PhysicsObject* PhysicsObject::ScalarDeletingDestructor(unsigned char flags)
{
    this->PhysicsObject::~PhysicsObject();
    if (flags & 1)
        operator delete(this);
    return this;
}

}
