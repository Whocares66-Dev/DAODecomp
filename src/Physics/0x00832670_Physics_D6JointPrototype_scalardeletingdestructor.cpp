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

class D6JointPrototype : public JointPrototype {
public:
    virtual ~D6JointPrototype() {}
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    virtual void CreateJoint();
    virtual void Clone();
    D6JointPrototype* ScalarDelete(unsigned char flags);
};
}

// FUNCTION: 0x00832670
Physics::D6JointPrototype* Physics::D6JointPrototype::ScalarDelete(unsigned char flags)
{
    this->D6JointPrototype::~D6JointPrototype();
    if (flags & 1)
        operator delete(this);
    return this;
}
