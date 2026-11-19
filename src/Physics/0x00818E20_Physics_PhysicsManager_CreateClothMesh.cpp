// Candidate for 0x00818E20 Physics::PhysicsManager::CreateClothMesh.

struct StreamHolder {
    int pad0;
    void* stream;
};

class ConvexMeshCache {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void* unk54(void* stream);
};

namespace Physics {
class PhysicsManager {
public:
    void* CreateClothMesh(StreamHolder* streamHolder);
private:
    int pad0[10];
    ConvexMeshCache* unk28;
};
}

// FUNCTION: 0x00818E20
void* Physics::PhysicsManager::CreateClothMesh(StreamHolder* streamHolder) {
    void* s = streamHolder->stream;
    return unk28->unk54(s);
}
