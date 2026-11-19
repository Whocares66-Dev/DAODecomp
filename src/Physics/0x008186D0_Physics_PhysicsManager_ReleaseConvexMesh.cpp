namespace Physics {
class ConvexMeshCache {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unkA();
    virtual void unkB();
    virtual void unkC();
    virtual void unkD();
    virtual void unkE();
    virtual void unkF();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void ReleaseMesh(void* mesh);
};

class PhysicsManager {
public:
    void ReleaseConvexMesh(void* mesh);
private:
    int pad0[10];
    ConvexMeshCache* unk28;
};
}

// FUNCTION: 0x008186D0
void Physics::PhysicsManager::ReleaseConvexMesh(void* mesh) {
    unk28->ReleaseMesh(mesh);
}
