namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    void* target;
    int unk4;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

class Stub {
public:
    int GetDword_0x0();
};

namespace Graphics {
class MaterialState {
public:
    void IsValid();
};

class MaterialStateManager {
public:
    static MaterialStateManager* Get();
    Multithreading::SynchSafePointer<int> FindOrLoad(void* name);
};

class ResourceHandle {
public:
    void* target;
    void operator=(int* src);
};

class MaterialPass {
public:
    char pad0[0x54];
    ResourceHandle field54;
    void LoadStateBlock(void* name);
};
}

// FUNCTION: 0x005062F0
void Graphics::MaterialPass::LoadStateBlock(void* name)
{
    if (field54.target == 0) {
        static Graphics::MaterialStateManager* s_stateManager = Graphics::MaterialStateManager::Get();
        Multithreading::SynchSafePointer<int> local = s_stateManager->FindOrLoad(name);
        if (local.target != 0) {
            Graphics::MaterialState* st = (Graphics::MaterialState*)((Stub*)&local)->GetDword_0x0();
            st->IsValid();
        }
        field54.operator=((int*)&local);
    }
}
