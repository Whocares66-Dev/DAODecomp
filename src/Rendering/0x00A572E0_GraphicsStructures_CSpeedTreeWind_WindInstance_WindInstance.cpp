namespace Math {
struct Matrix4x4f {
    float m[16];
};
class VectorUA4f {
public:
    VectorUA4f();
    ~VectorUA4f() {}
    float v[4];
};
class Matrix4x4fArray {
public:
    Matrix4x4fArray(unsigned int n);
    void Free() throw();
    ~Matrix4x4fArray() { Free(); }
    Matrix4x4f* data;
    unsigned int count;
};
}

template<class T>
class FixedArray {
public:
    FixedArray(unsigned int count);
    void Free() throw();
    ~FixedArray() { Free(); }
    T* data;
    unsigned int count;
};

namespace Graphics {
class IWindInstance {
public:
    virtual ~IWindInstance();
    virtual void vf04() = 0;
    virtual void GetSmoothedOscillationValues(float* out3) = 0;
    virtual void vf0C() = 0;
    virtual void* GetWindMatrix(unsigned int index) = 0;
    virtual void vf14() = 0;
    virtual void* GetLeafAngleMatrix(unsigned int index) = 0;
    virtual bool GetRustleAngles(void* out) = 0;
    virtual bool GetRockAngles(void* out) = 0;
    virtual void GetElapsedTime() = 0;
    virtual void* GetOwnerParameters() = 0;
};
}

struct S1 {
    float a;
    S1() : a(0.0f) {}
};

namespace GraphicsStructures {
namespace CSpeedTreeWind {
class WindInstance : public Graphics::IWindInstance {
public:
    WindInstance(void* owner);
    virtual ~WindInstance();
    virtual void vf04();
    virtual void GetSmoothedOscillationValues(float* out3);
    virtual void vf0C();
    virtual void* GetWindMatrix(unsigned int index);
    virtual void vf14();
    virtual void* GetLeafAngleMatrix(unsigned int index);
    virtual bool GetRustleAngles(void* out);
    virtual bool GetRockAngles(void* out);
    virtual void GetElapsedTime();
    virtual void* GetOwnerParameters();
    void SetMatrixAndLeafAngleCounts(int numWindMatrices, int numLeafAngles);
    void* owner;
    float unk8;
    float unkC;
    float unk10;
    S1 s14;
    FixedArray<unsigned int> field_0x18;
    float unk20;
    FixedArray<unsigned int> field_0x24;
    float unk2C;
    FixedArray<unsigned int> rockAngles;
    float unk38;
    FixedArray<unsigned int> rustleAngles;
    Math::VectorUA4f v44;
    Math::VectorUA4f v54;
    Math::VectorUA4f v64;
    Math::VectorUA4f v74;
    float unk84;
    Math::Matrix4x4fArray windMatrices;
    Math::Matrix4x4fArray leafAngleMatrices;
    float phase;
};
}
}

// FUNCTION: 0x00A572E0
GraphicsStructures::CSpeedTreeWind::WindInstance::WindInstance(void* owner)
    : owner(owner), unk8(0.0f), unkC(0.0f), unk10(0.0f),
      field_0x18(0), unk20(0.0f), field_0x24(0), unk2C(0.0f),
      rockAngles(0), unk38(0.0f), rustleAngles(0), unk84(0.0f),
      windMatrices(0), leafAngleMatrices(0), phase(0.0f)
{
    SetMatrixAndLeafAngleCounts(1, 1);
}
