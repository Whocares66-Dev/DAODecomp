namespace std {
struct wstring {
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
    JointPrototype(const std::wstring& name);
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint() = 0;
    virtual JointPrototype* Clone() = 0;
    virtual ~JointPrototype();
    void CopyCommonFieldsTo(void* dest);
    int pad0[(0xa0 - 4) / 4];
};

class PointInPlaneJointPrototype : public Physics::JointPrototype {
public:
    PointInPlaneJointPrototype(const std::wstring& name) : JointPrototype(name) {}
    virtual ~PointInPlaneJointPrototype() {}
    virtual void CreateJoint();
    virtual JointPrototype* Clone();
};
}

// FUNCTION: 0x00836E80
Physics::JointPrototype* Physics::PointInPlaneJointPrototype::Clone()
{
    JointPrototype* n = new PointInPlaneJointPrototype(L"");
    CopyCommonFieldsTo(n);
    return n;
}
