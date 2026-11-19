namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

namespace ECBase {
template<class T> class ECList {
public:
    bool Contains(void* value);
};
}

class CProjectile {
public:
    virtual ~CProjectile();
    void Start(void* area);
    void* GetAttackRecord();
    void* GetRecordHolder();
    char pad0[0x4a8 - 0x4];
    unsigned int pickTarget;
    char pad1[0x4b8 - 0x4ac];
    unsigned char flag4b8;
    char pad2[0x4c0 - 0x4b9];
    int field4c0;
};

class CProjectileManager {
public:
    virtual void RemoveProjectile(unsigned int id);
    virtual void RemoveAllProjectiles();
    virtual ~CProjectileManager();
    virtual void Update(float dt);
    char pad0[0x18];
    ECBase::ECList<unsigned int> active;
    unsigned int PickTargetHook(int result);
    void StartProjectile(void* projectile, void* arg);
};

// FUNCTION: 0x00679B10
void CProjectileManager::StartProjectile(void* projectile, void* arg)
{
    CProjectile* p = (CProjectile*)projectile;
    unsigned int id = (unsigned int)((SmartData::Attribute*)((char*)p + 4))->Get();
    if (active.Contains(&id)) {
        p->Start(arg);
        if (p->field4c0 == -1) {
            return;
        }
        unsigned int r;
        if (p->flag4b8 != 0) {
            r = *(unsigned int*)((char*)p->GetRecordHolder() + 0x40);
            if (r != 0) {
                p->pickTarget = r;
                return;
            }
        }
        int rec = *(int*)p->GetAttackRecord();
        p->pickTarget = PickTargetHook(rec);
    }
    else {
        if (p) {
            delete p;
        }
    }
}
