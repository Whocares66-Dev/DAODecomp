void __cdecl operator delete(void*);

namespace Physics {
class JointPrototype {
public:
    JointPrototype();
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other) = 0;
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    int pad0[0x27];
};

class DistanceJointPrototype : public JointPrototype {
public:
    virtual ~DistanceJointPrototype() {}
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    virtual void CreateJoint();
    virtual void Clone();
    DistanceJointPrototype* ScalarDelete(unsigned char flags);
};
}

// FUNCTION: 0x008328A0
Physics::DistanceJointPrototype* Physics::DistanceJointPrototype::ScalarDelete(unsigned char flags)
{
    this->DistanceJointPrototype::~DistanceJointPrototype();
    if (flags & 1)
        operator delete(this);
    return this;
}
