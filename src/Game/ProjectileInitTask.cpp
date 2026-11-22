#include "../../include/ProjectileInitTask.h"
#include "TwoDimArrayCache.h"
// Isolate the cache header auxiliary base skeleton from the full cache API.
#define TwoDimArrayCache ProjectileCacheHeaderBase
#include "ProjectileCache.h"
#undef TwoDimArrayCache

// The published headers carry incompatible auxiliary skeletons. Keep their
// unused dependencies distinct while adopting the two owner declarations.
#define pair ProjectileManagerPair
#define list ProjectileManagerList
#define ListQueue ProjectileManagerListQueue
#define Attribute ProjectileManagerAttribute
#define Task ProjectileManagerTask
#define TwoDimArrayCache ProjectileManagerCache
#define g_projectileCache g_projectileManagerCache
#include "CProjectileManager.h"
#undef g_projectileCache
#undef TwoDimArrayCache
#undef Task
#undef Attribute
#undef ListQueue
#undef list
#undef pair

namespace Core {
template <class T>
class VectorHolder {
public:
    void VectorRemoveValue(T* value);
};
}

extern ProjectileCache g_projectileCache;

ProjectileInitTask::ProjectileInitTask(ProjectileObj* projectile, void* area) : Multithreading::Task(1)
{
    this->projectile = projectile;
    this->area = area;
}

// From src/Game/0x00679BE0_ProjectileInitTask_Execute.cpp
// FUNCTION: 0x00679BE0
int ProjectileInitTask::Execute(float arg)
{
    CProjectileManager* mgr = *reinterpret_cast<CProjectileManager**>(reinterpret_cast<char*>(g_clientExoApp) + 0x104);
    ProjectileObj* p = this->projectile;
    if (mgr != 0) {
        void* v = p->attr.Get();
        reinterpret_cast<Core::VectorHolder<void*>*>(&mgr->loading)->VectorRemoveValue(&v);
        reinterpret_cast<TwoDimArrayCache*>(&g_projectileCache)->ReleaseReference(this->projectile->key);
        mgr->StartProjectile(this->projectile, this->area);
    } else {
        if (p != 0) {
            p->Release(1);
        }
    }
    delete this;
    return 3;
}


