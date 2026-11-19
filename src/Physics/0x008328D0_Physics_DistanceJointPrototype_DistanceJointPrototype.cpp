namespace Physics {
class JointPrototype {
public:
    JointPrototype(int flags);
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other) = 0;
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    int pad0[0x27];
};

struct Vec3 {
    float x, y, z;
    Vec3() : x(0), y(0), z(0) {}
};

class DistanceJointPrototype : public JointPrototype {
public:
    DistanceJointPrototype(int flags);
    virtual ~DistanceJointPrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    virtual void CreateJoint();
    virtual void Clone();
    float unkA0;
    float unkA4;
    Vec3 v;
    unsigned int unkB4;
};
}

// FUNCTION: 0x008328D0
Physics::DistanceJointPrototype::DistanceJointPrototype(int flags)
    : JointPrototype(flags)
{
    unkA0 = 0.0f;
    unkB4 = 0;
    unkA4 = 0.0f;
}
