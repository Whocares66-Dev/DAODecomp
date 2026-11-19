namespace Physics {
class TriangleMeshBackend {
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
    virtual void ReleaseTriangleMesh(void* mesh);
};

class PhysicsManager {
public:
    void ReleaseTriangleMesh(void* mesh);
private:
    int pad0[10];
    TriangleMeshBackend* backend;
};
}

// FUNCTION: 0x008186C0
void Physics::PhysicsManager::ReleaseTriangleMesh(void* mesh) {
    backend->ReleaseTriangleMesh(mesh);
}
