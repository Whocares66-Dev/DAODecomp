void __cdecl operator delete(void*);

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    JointPrototype();
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
};

class FixedJointPrototype : public Physics::JointPrototype {
public:
    virtual ~FixedJointPrototype() {}
    virtual void CreateJoint();
    virtual void Clone();
    FixedJointPrototype* ScalarDelete(unsigned char flags);
};

// FUNCTION: 0x005AF2B0
FixedJointPrototype* FixedJointPrototype::ScalarDelete(unsigned char flags)
{
    this->FixedJointPrototype::~FixedJointPrototype();
    if (flags & 1)
        operator delete(this);
    return this;
}
}
