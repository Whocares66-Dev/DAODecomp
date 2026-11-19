namespace Physics {

class MemoryReadStream {
public:
    MemoryReadStream(int a, int b) : unk4(a), unk8(a), unkC(b) {}
    virtual ~MemoryReadStream() {}
    int unk4;
    int unk8;
    int unkC;
};

class MemoryStream {
public:
    MemoryReadStream MakeReadStream();
};

class ConvexMeshCooker {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void* CreateMesh(const MemoryReadStream& rs);
};

class PhysicsManager {
public:
    virtual ~PhysicsManager();
    void* CreateConvexMesh(void* stream);
private:
    int unk4[9];
    ConvexMeshCooker* cooker;
};

}

// FUNCTION: 0x00818DC0
void* Physics::PhysicsManager::CreateConvexMesh(void* stream) {
    return cooker->CreateMesh(static_cast<MemoryStream*>(stream)->MakeReadStream());
}
