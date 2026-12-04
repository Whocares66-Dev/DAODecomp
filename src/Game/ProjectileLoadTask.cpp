// The original translation unit of the object 0x006796F0..0x006797D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CProjectileManager.h"
#include "CProjectile.h"
#include "CClientExoApp.h"
#include "ProjectileCache.h"
#include "ProjectileLoadTask.h"
#include "ProjectileInitTask.h"
#include "Multithreading/ThreadManager.h"
#include <stdlib.h>
#include <stddef.h>

namespace Multithreading
{
unsigned int GetCurrentThreadId();

}

extern CClientExoApp *g_clientExoApp;

extern ProjectileCache g_projectileCache;

extern unsigned int g_graphicsThreadId;

// The exe calls these list and vector members out of line.
typedef ECBase::ECList<unsigned int>::Cursor ActiveCursor;

namespace std
{
template __declspec(noinline) ActiveCursor::pair(); // 0x005389F0

template __declspec(noinline) list<unsigned int>::size_type list<unsigned int>::size() const; // 0x007B51E0

template __declspec(noinline) void list<unsigned int>::push_back(const unsigned int &value); // 0x00698C30

} // namespace std

typedef char CProjectileManager_hitHooks_at_0x4[offsetof(CProjectileManager, hitHooks) == 0x4 ? 1 : -1];

typedef char CProjectileManager_active_at_0x1C[offsetof(CProjectileManager, active) == 0x1C ? 1 : -1];

typedef char CProjectileManager_loading_at_0x2C[offsetof(CProjectileManager, loading) == 0x2C ? 1 : -1];

typedef char CProjectileManager_size_0x3C[sizeof(CProjectileManager) == 0x3C ? 1 : -1];

// From src/Game/ProjectileLoadTask.cpp
// FUNCTION: 0x006796F0
ProjectileLoadTask::ProjectileLoadTask(CProjectile *projectile, CCArea *area) : Multithreading::Task(5)
{
    this->projectile = projectile;
    this->area = area;
}

// FUNCTION: 0x00679720
int ProjectileLoadTask::Execute(float dt)
{
    this->projectile->LoadModel();
    ProjectileInitTask *init = new ProjectileInitTask(this->projectile, this->area);
    Multithreading::ThreadManager::Get()->QueueTask(init, 0);
    delete this;
    return 3;
}
