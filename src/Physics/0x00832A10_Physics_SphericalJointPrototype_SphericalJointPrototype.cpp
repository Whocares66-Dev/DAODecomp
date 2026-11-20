extern float DAT_00AF7498;

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    JointPrototype();
    virtual ~JointPrototype() {}
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    int pad0[0x27];
};
}

namespace Physics {
struct V3Z { float x, y, z; __forceinline V3Z() { x = 0.0f; y = 0.0f; z = 1.0f; } };
struct V3O { float x, y, z; __forceinline V3O() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct MatB0 { float s; float f[6];
  __forceinline MatB0() { s = DAT_00AF7498; f[0]=0.0f; f[1]=0.0f; f[3]=0.0f; f[4]=0.0f; f[2]=1.0f; f[5]=1.0f; } };
struct MatD4 { float a, b, c;
  __forceinline MatD4() { a=0.0f; b=0.0f; c=1.0f; } };
struct Z9 { float z[9];
  __forceinline Z9() { z[0]=0.0f; z[1]=0.0f; z[2]=0.0f; z[3]=0.0f; z[4]=0.0f; z[5]=0.0f; z[6]=0.0f; z[7]=0.0f; z[8]=0.0f; } };
}

namespace Physics {
class SphericalJointPrototype : public JointPrototype {
public:
    SphericalJointPrototype();
    virtual ~SphericalJointPrototype() {}
    virtual void GetMemoryFootprint(int* size, int* other);
    virtual void CreateJoint();
    virtual void Clone();
    V3Z a0;
    int unkAC;
    MatB0 m;
    MatD4 d;
    Z9 e;
    int flags;
    int unk100;
};
}

// FUNCTION: 0x00832A10
Physics::SphericalJointPrototype::SphericalJointPrototype()
{
    flags = 0;
    unk100 = 0;
}
