namespace std {
template<class T> class vector {
public:
    vector(unsigned int count = 0);
    ~vector();
private:
    int pad[4];
};
class wstring {
public:
    wstring();
    ~wstring();
private:
    int pad[7];
};
}

class NxShape;
class Holder24;
class IMemoryFootprint;

namespace Physics {
class IPhysicsActor {
public:
    ~IPhysicsActor();
};

class PhysicsActor : public IPhysicsActor {
public:
    PhysicsActor(int a, int b);
    virtual ~PhysicsActor();
    virtual void GetMemoryFootprint(int* size, int* extra);
private:
    int memFoot;                        // +4
    Holder24* owner;                    // +8
    std::vector<unsigned int> v0C;      // +0xC
    IMemoryFootprint* memoryOwner;      // +0x1C
    bool unk20;                         // +0x20
    std::wstring name;                  // +0x24
    int unk40;                          // +0x40
    int unk44;                          // +0x44
    int pad48;                          // +0x48
    std::vector<NxShape*> v4C;          // +0x4C
    std::vector<NxShape*> v5C;          // +0x5C
    std::vector<unsigned int> v6C;      // +0x6C
    std::vector<unsigned int> v7C;      // +0x7C
    std::vector<unsigned int> v8C;      // +0x8C
    std::vector<unsigned int> v9C;      // +0x9C
    std::vector<unsigned int> vAC;      // +0xAC
    std::vector<unsigned int> vBC;      // +0xBC
};
}

// FUNCTION: 0x0081EFC0
Physics::PhysicsActor::PhysicsActor(int a, int b)
    : memFoot(a), owner((Holder24*)b), v0C(0), memoryOwner(0), unk20(false), name(), unk40(-1), unk44(-1),
      v4C(0), v5C(0), v6C(0), v7C(0), v8C(0), v9C(0), vAC(0), vBC(0) {
}
