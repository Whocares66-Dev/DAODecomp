#include <xmmintrin.h>

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Physics {

class JointPrototype {
public:
    virtual ~JointPrototype() {}
    int pad0[0x27];
    void CopyCommonFieldsTo(void* dest);
};

class SphericalJointPrototype : public JointPrototype {
public:
    SphericalJointPrototype(const std::wstring& name);
    SphericalJointPrototype* Clone();
    __m128 unkA0;
    float unkB0;
    unsigned int unkB4, unkB8, unkBC, unkC0, unkC4, unkC8;
    unsigned int unkCC, unkD0, unkD4;
    unsigned int unkD8, unkDC, unkE0, unkE4, unkE8, unkEC, unkF0, unkF4, unkF8, unkFC;
    unsigned int unk100[4];
};

}

// FUNCTION: 0x008334E0
Physics::SphericalJointPrototype* Physics::SphericalJointPrototype::Clone()
{
    SphericalJointPrototype* dest = new SphericalJointPrototype(L"");
    CopyCommonFieldsTo(dest);
    dest->unkB4 = unkB4;
    dest->unkB8 = unkB8;
    dest->unkBC = unkBC;
    dest->unkC0 = unkC0;
    dest->unkC4 = unkC4;
    dest->unkC8 = unkC8;
    dest->unkA0 = unkA0;
    dest->unkB0 = unkB0;
    dest->unkD8 = unkD8;
    dest->unkDC = unkDC;
    dest->unkE0 = unkE0;
    dest->unkE4 = unkE4;
    dest->unkE8 = unkE8;
    dest->unkEC = unkEC;
    dest->unkF0 = unkF0;
    dest->unkF4 = unkF4;
    dest->unkF8 = unkF8;
    dest->unkFC = unkFC;
    return dest;
}
