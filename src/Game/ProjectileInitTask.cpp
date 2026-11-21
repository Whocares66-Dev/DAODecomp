#include "../../include/ProjectileInitTask.h"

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

ProjectileInitTask::ProjectileInitTask(ProjectileObj* projectile, void* area) : Multithreading::Task(1)
{
    this->projectile = projectile;
    this->area = area;
}

// From src/Game/0x00679BE0_ProjectileInitTask_Execute.cpp
// FUNCTION: 0x00679BE0
int ProjectileInitTask::Execute(float arg)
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


