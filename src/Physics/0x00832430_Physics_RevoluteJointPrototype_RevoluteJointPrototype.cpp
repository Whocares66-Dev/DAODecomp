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
    JointPrototype(int p);
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    int pad0[(0xA0 - 4) / 4];
};
}

struct V3 {
    float x, y, z;
    V3() : x(0), y(0), z(1.0f) {}
};

struct Z3 { float x, y, z; Z3() : x(0), y(0), z(0) {} };
struct W { unsigned a, b; W() : a(0), b(0) {} };

namespace Physics {
class RevoluteJointPrototype : public Physics::JointPrototype {
public:
    RevoluteJointPrototype(int p);
    virtual ~RevoluteJointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint();
    virtual void Clone();
    V3 a;
    V3 b;
    int pad_b8[3];
    Z3 c;
    float field_0xD0;
    float field_0xD4;
    W w;
};
}

// FUNCTION: 0x00832430
Physics::RevoluteJointPrototype::RevoluteJointPrototype(int p)
    : JointPrototype(p)
{
    field_0xD0 = 1.0f;
    field_0xD4 = 0.0872f;
}
