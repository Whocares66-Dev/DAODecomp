// Candidate for 0x005AF300 Physics::PointInPlaneJointPrototype::~PointInPlaneJointPrototype.

void operator delete(void*);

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
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~JointPrototype();
};

class PointInPlaneJointPrototype : public Physics::JointPrototype {
public:
    PointInPlaneJointPrototype();
    virtual ~PointInPlaneJointPrototype() {}
    virtual void CreateJoint();
    virtual void Clone();
    PointInPlaneJointPrototype* DeletingDtor(unsigned char flags);
};
}

Physics::PointInPlaneJointPrototype::PointInPlaneJointPrototype()
{
}

// FUNCTION: 0x005AF300
Physics::PointInPlaneJointPrototype* Physics::PointInPlaneJointPrototype::DeletingDtor(unsigned char flags)
{
    this->Physics::PointInPlaneJointPrototype::~PointInPlaneJointPrototype();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
