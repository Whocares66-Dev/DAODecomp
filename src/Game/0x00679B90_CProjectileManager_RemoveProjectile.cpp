namespace Core {
template<class T> class ListQueue {
public:
    int unk0, unk4, unk8, unkC;
    __declspec(noalias) void ListRemoveValue(const T* value);
};
}

namespace std {
template<class T> class vector {
public:
    int unk0, unk4, unk8, unkC;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __declspec(noalias) bool VectorContains(const T* value);
};
template<class T> class list {
public:
    int unk0, unk4, unk8, unkC;
    ~list() throw();
};
}

class CProjectile {
public:
    virtual void Destroy(unsigned int flag);
};

class CClientExoApp {
public:
    CProjectile* GetProjectileById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CProjectileManager {
public:
    virtual void RemoveProjectile(unsigned int id);
    virtual void RemoveAllProjectiles();
    virtual ~CProjectileManager();
    virtual void Update(float dt);
    int hitHooks[2];
    int missHooks[2];
    int result4Hooks[2];
    Core::ListQueue<unsigned int> active;
    std::vector<unsigned int> loading;
};

// FUNCTION: 0x00679B90
void CProjectileManager::RemoveProjectile(unsigned int id)
{
    active.ListRemoveValue(&id);
    if (!loading.VectorContains(&id)) {
        CProjectile* p = g_clientExoApp->GetProjectileById(id);
        if (p) {
            id = 1;
            p->Destroy(id);
        }
    }
}
