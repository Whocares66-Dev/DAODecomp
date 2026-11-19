namespace std {
struct _Tree_iterator_stub {
    int unk0;
    int unk4;
};
template<class K, class V> struct pair {
    K first;
    V second;
    pair();
};
}

namespace SmartData {
class Attribute {
public:
    int unk0;
    unsigned int Get();
};
}

class Projectile {
public:
    int unk0;
    SmartData::Attribute attr;
    char pad8[0x441 - 8];
    unsigned char flag441;
    char pad442[0x4c0 - 0x442];
    unsigned int target4c0;
};

class CClientExoApp {
public:
    Projectile* GetProjectileById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

namespace ECBase {
template<class T> class ECList {
public:
    int unk0, unk4, unk8, unkC;
    T* GetNext_0xC(std::pair<std::_Tree_iterator_stub, unsigned char>* out);
    T* ListFrontOrDefault(std::pair<std::_Tree_iterator_stub, unsigned char>* out);
};
}

class CProjectileManager {
public:
    virtual void RemoveProjectile(unsigned int id);
    virtual void RemoveAllProjectiles();
    virtual ~CProjectileManager();
    virtual void Update(float dt);
    int hitHooks[2];
    int missHooks[2];
    int result4Hooks[2];
    ECBase::ECList<unsigned int> active;
    void RemoveProjectilesStuckInTarget(unsigned int targetId);
};

// FUNCTION: 0x00679A00
void CProjectileManager::RemoveProjectilesStuckInTarget(unsigned int targetId)
{
    std::pair<std::_Tree_iterator_stub, unsigned char> r;
    ECBase::ECList<unsigned int>* list = &active;
    unsigned int* p = list->ListFrontOrDefault(&r);
    unsigned int id = *p;
    while (r.second == 1) {
        p = list->GetNext_0xC(&r);
        unsigned int next = *p;
        Projectile* proj = g_clientExoApp->GetProjectileById(id);
        if (proj != 0 && proj->flag441 != 0 && proj->target4c0 == targetId) {
            this->RemoveProjectile(proj->attr.Get());
        }
        id = next;
    }
}
