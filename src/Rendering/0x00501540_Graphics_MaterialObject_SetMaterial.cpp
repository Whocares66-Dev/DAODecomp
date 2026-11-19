namespace Multithreading {
struct SynchSafePointer {
    int pad0[2];
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

struct ResourceHandle {
    void* ptr;
    void operator=(const Multithreading::SynchSafePointer& p);
};

struct DwordSource {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned int v5();
};

struct Stub {
    DwordSource* GetDword_0x0();
};

namespace Graphics {
struct MaterialManager {
    static MaterialManager* Get();
    Multithreading::SynchSafePointer GetMaterial(void* name, unsigned int id);
};

struct MaterialObject {
    char pad0[0x8];
    ResourceHandle handle;
    char pad1[0x70 - 0x8 - sizeof(ResourceHandle)];
    unsigned int materialId;
    unsigned int unk74;
    void SetMaterial(void* name);
};
}

// FUNCTION: 0x00501540
void Graphics::MaterialObject::SetMaterial(void* name)
{
    MaterialManager* mgr = MaterialManager::Get();
    handle = mgr->GetMaterial(name, materialId);
    DwordSource* src = ((Stub*)&handle)->GetDword_0x0();
    unk74 = src->v5();
}
