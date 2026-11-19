namespace Multithreading {

class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual Task* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
};

}

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

namespace Core {
template <class T>
class VectorHolder {
public:
    void VectorRemoveValue(T* value);
};
}

class TwoDimArrayCache {
public:
    void ReleaseReference(unsigned int key);
};

class CProjectileManager {
public:
    char pad0[0x2c];
    Core::VectorHolder<void*> loading;
    void StartProjectile(void* projectile, void* area);
};

class CClientExoApp {
public:
    char pad0[0x104];
    CProjectileManager* projectileManager;
};

extern CClientExoApp* g_clientExoApp;
extern TwoDimArrayCache g_projectileCache;

class ProjectileObj {
public:
    virtual void Release(int flag);
    SmartData::Attribute attr;
    char pad1[0x4a4 - 5];
    unsigned int key;
};

class ProjectileInitTask : public Multithreading::Task {
public:
    virtual unsigned int Execute(int arg);
    char pad4[0x14];
    ProjectileObj* projectile;
    void* area;
};

// FUNCTION: 0x00679BE0
unsigned int ProjectileInitTask::Execute(int arg)
{
    CProjectileManager* mgr = g_clientExoApp->projectileManager;
    ProjectileObj* p = this->projectile;
    if (mgr != 0) {
        void* v = p->attr.Get();
        mgr->loading.VectorRemoveValue(&v);
        g_projectileCache.ReleaseReference(this->projectile->key);
        mgr->StartProjectile(this->projectile, this->area);
    } else {
        if (p != 0) {
            p->Release(1);
        }
    }
    delete this;
    return 3;
}
