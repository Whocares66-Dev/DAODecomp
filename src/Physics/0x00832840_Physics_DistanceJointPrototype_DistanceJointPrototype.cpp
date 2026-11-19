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

struct Data {
    float a, b, c, d;
    Data() : a(0), b(0), c(0), d(0) {}
};

class DistanceJointPrototype : public JointPrototype {
public:
    DistanceJointPrototype();
    virtual ~DistanceJointPrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    virtual void CreateJoint();
    virtual void Clone();
    float unkA0;
    Data v;
    unsigned int unkB4;
};
}

// FUNCTION: 0x00832840
Physics::DistanceJointPrototype::DistanceJointPrototype()
    : unkA0(0.0f)
{
    unkB4 = 0;
}
