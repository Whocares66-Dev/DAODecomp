#include <xmmintrin.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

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
    JointPrototype();
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint() = 0;
    virtual JointPrototype* Clone() = 0;
    int pad0[0x9C / 4];
    void CopyCommonFieldsTo(void* dest);
};

class PulleyJointPrototype : public Physics::JointPrototype {
public:
    PulleyJointPrototype();
    PulleyJointPrototype(const std::wstring& name);
    virtual ~PulleyJointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint();
    virtual PulleyJointPrototype* Clone();
    V3 a;
    int padAC;
    V3 b;
    int padBC;
    float c0, c4, c8;
    int cc;
    V3 d;
    int padDC;
};
}

// FUNCTION: 0x00833250
Physics::PulleyJointPrototype* Physics::PulleyJointPrototype::Clone() {
    PulleyJointPrototype* dest = new PulleyJointPrototype(L"");
    CopyCommonFieldsTo(dest);
    *(__m128*)&dest->a = *(__m128*)&a;
    *(__m128*)&dest->b = *(__m128*)&b;
    dest->c0 = c0;
    dest->c4 = c4;
    dest->c8 = c8;
    dest->cc = cc;
    dest->d = d;
    return dest;
}
