namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    T* target;
    int unk4;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace Graphics {
class MaterialObjectInstance {
public:
    int pad0[0x38];
    MaterialObjectInstance(Multithreading::SynchSafePointer<int>* p);
};

class MaterialObjectManager {
public:
    int pad0[1];
    Multithreading::SynchSafePointer<int> GetObject(void* name);
    void* CreateInstance(void* name);
};
}

void* __cdecl operator_new(unsigned int size);

// FUNCTION: 0x004F79E0
void* Graphics::MaterialObjectManager::CreateInstance(void* name)
{
    Multithreading::SynchSafePointer<int> local = GetObject(name);
    if (local.target == 0) {
        return 0;
    }
    Graphics::MaterialObjectInstance* inst = new Graphics::MaterialObjectInstance(&local);
    return inst;
}
