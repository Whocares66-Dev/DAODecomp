#include <windows.h>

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

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    int pad0[(0xa0 - 4) / 4];
    JointPrototype(const std::wstring& name);
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint() = 0;
    virtual JointPrototype* Clone() = 0;
    void CopyCommonFieldsTo(void* dest);
};

class PointOnLineJointPrototype : public Physics::JointPrototype {
public:
    PointOnLineJointPrototype(const std::wstring& name) : JointPrototype(name) {}
    virtual ~PointOnLineJointPrototype() {}
    virtual void CreateJoint();
    virtual JointPrototype* Clone();
};

// FUNCTION: 0x00836F30
JointPrototype* PointOnLineJointPrototype::Clone()
{
    JointPrototype* r = new PointOnLineJointPrototype(L"");
    this->CopyCommonFieldsTo(r);
    return r;
}
}
