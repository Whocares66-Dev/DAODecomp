#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Physics {
class JointPrototype {
public:
    JointPrototype();
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other) = 0;
    virtual void CreateJoint() = 0;
    virtual void* Clone() = 0;
    int pad0[0x27];
    void CopyCommonFieldsTo(void* dest);
};

class DistanceJointPrototype : public JointPrototype {
public:
    DistanceJointPrototype(const std::wstring& name);
    virtual ~DistanceJointPrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    virtual void CreateJoint();
    virtual void* Clone();
    float unkA0;
    float unkA4;
    unsigned int unkA8;
    unsigned int unkAC;
    unsigned int unkB0;
    unsigned int unkB4;
    int pad1[2];
};
}

// FUNCTION: 0x00833150
void* Physics::DistanceJointPrototype::Clone()
{
    Physics::DistanceJointPrototype* dest = new Physics::DistanceJointPrototype(L"");
    CopyCommonFieldsTo(dest);
    dest->unkA0 = unkA0;
    dest->unkA4 = unkA4;
    dest->unkA8 = unkA8;
    dest->unkAC = unkAC;
    dest->unkB0 = unkB0;
    dest->unkB4 = unkB4;
    return dest;
}
