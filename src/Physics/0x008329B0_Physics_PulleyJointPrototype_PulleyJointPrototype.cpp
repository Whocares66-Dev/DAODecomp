namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

struct V3 {
    float x, y, z;
    V3() : x(0), y(0), z(0) {}
};

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    JointPrototype(int kind);
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    int padJ[(0xA0 - 4) / 4];
};

class PulleyJointPrototype : public Physics::JointPrototype {
public:
    PulleyJointPrototype(int kind);
    virtual ~PulleyJointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint();
    virtual void Clone();
    V3 a;
    int padAC;
    V3 b;
    int padBC;
    float c0, c4, c8;
    unsigned int flags;
};
}

// FUNCTION: 0x008329B0
Physics::PulleyJointPrototype::PulleyJointPrototype(int kind) : Physics::JointPrototype(kind) {
    c0 = 0.0f;
    flags = 0;
    c4 = 1.0f;
    c8 = 1.0f;
}
