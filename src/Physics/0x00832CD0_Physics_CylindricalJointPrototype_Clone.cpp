void* __cdecl operator_new(unsigned int size);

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
    JointPrototype();
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint() = 0;
    virtual void* Clone() = 0;
    void CopyCommonFieldsTo(void* dest);
};

class CylindricalJointPrototype : public Physics::JointPrototype {
public:
    CylindricalJointPrototype();
    CylindricalJointPrototype(const std::wstring& name);
    virtual ~CylindricalJointPrototype();
    virtual void CreateJoint();
    virtual void* Clone();
    int pad0[0x27];
};
}

// FUNCTION: 0x00832CD0
void* Physics::CylindricalJointPrototype::Clone()
{
    Physics::CylindricalJointPrototype* dest = new Physics::CylindricalJointPrototype(L"");
    CopyCommonFieldsTo(dest);
    return dest;
}
