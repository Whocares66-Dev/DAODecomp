namespace Physics {
class MemoryReadStream {
public:
    virtual ~MemoryReadStream() {}
    int unk4;
    int unk8;
    int unkC;
};

class MemoryStream {
public:
    MemoryReadStream MakeReadStream();
};

class PhysicsScene {
public:
    char pad0[0x24];
    void* sceneObject;
};

class PhysicsCloth {
public:
    virtual ~PhysicsCloth() {}
    bool CreateClothMesh();

    void* description;
    void* meshData;
    void* physicsObject;
    PhysicsScene* scene;
    void* simulatableNode;
    void* nxCloth;
    void* nxClothMesh;
    int collisionGroup;
};
}

struct DescOwner {
    char pad0[0xe8];
    Physics::MemoryStream* stream;
};

class ClothMeshFactory {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void* CreateFromStream(void* buf);
};

typedef void* (__thiscall *Fn0)(void*);

// FUNCTION: 0x00830430
bool Physics::PhysicsCloth::CreateClothMesh()
{
    if (nxClothMesh != 0) {
        return false;
    }
    Physics::MemoryStream* ms = ((DescOwner*)description)->stream;
    if (ms == 0) {
        return false;
    }
    Physics::MemoryReadStream buf = ms->MakeReadStream();
    PhysicsScene* sc = scene;
    void* obj = sc->sceneObject;
    void** vt = *(void***)obj;
    Fn0 f = (Fn0)vt[0x55];
    ClothMeshFactory* r = (ClothMeshFactory*)f(obj);
    void* res = r->CreateFromStream(&buf);
    nxClothMesh = res;
    return res != 0;
}
