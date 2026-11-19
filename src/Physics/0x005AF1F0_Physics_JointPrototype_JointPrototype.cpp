namespace std {
class wstring {
public:
    ~wstring();
    int pad[6];
};
}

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
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    int pad0[0x1e];
    std::wstring name;
    int pad1[0x10];
};
}

// FUNCTION: 0x005AF1F0
Physics::JointPrototype::~JointPrototype()
{
}
