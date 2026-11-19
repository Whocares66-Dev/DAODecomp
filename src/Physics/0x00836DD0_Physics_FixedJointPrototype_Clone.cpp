void* __cdecl operator_new(unsigned int size);

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

__forceinline void* operator new(unsigned int, void* p) { return p; }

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
    int pad0[0x27];
    JointPrototype(const std::wstring& name);
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint() = 0;
    virtual JointPrototype* Clone() = 0;
    void CopyCommonFieldsTo(void* dest);
};

class FixedJointPrototype : public JointPrototype {
public:
    FixedJointPrototype(const std::wstring& name) : JointPrototype(name) {}
    FixedJointPrototype();
    virtual ~FixedJointPrototype() {}
    virtual void CreateJoint();
    virtual JointPrototype* Clone();
};
}

namespace Physics {
// FUNCTION: 0x00836DD0
JointPrototype* FixedJointPrototype::Clone()
{
    JointPrototype* result = new FixedJointPrototype(L"");
    CopyCommonFieldsTo(result);
    return result;
}
}
