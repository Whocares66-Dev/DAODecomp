// The original translation unit of the object 0x00679670..0x0067A050 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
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

unsigned int g_graphicsThreadId;

// The exe calls these list and vector members out of line.
typedef ECBase::ECList<unsigned int>::Cursor ActiveCursor;

namespace std
{
template __declspec(noinline) ActiveCursor::pair(); // 0x005389F0

template __declspec(noinline) void list<unsigned int>::push_back(const unsigned int &value); // 0x00698C30

} // namespace std

typedef char CProjectileManager_hitHooks_at_0x4[offsetof(CProjectileManager, hitHooks) == 0x4 ? 1 : -1];

typedef char CProjectileManager_active_at_0x1C[offsetof(CProjectileManager, active) == 0x1C ? 1 : -1];

typedef char CProjectileManager_loading_at_0x2C[offsetof(CProjectileManager, loading) == 0x2C ? 1 : -1];

typedef char CProjectileManager_size_0x3C[sizeof(CProjectileManager) == 0x3C ? 1 : -1];

#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <math.h>
#include <ostream>
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <dao_x87.h>
#include <xmmintrin.h>

static __forceinline float Len2(Vector3 v)
{
    return v.y * v.y + v.x * v.x + v.z * v.z;
}

__forceinline void Multiply(volatile float &out, const volatile float &a, float b)
{
    out = a * b;
}

#include "Math/Float4.h"

// From src/Game/0x00679670_CProjectile_New.cpp
// FUNCTION: 0x00679670
CProjectile *CProjectileManager::NewProjectile()
{
    return new CProjectile();
}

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

// From src/Game/0x006797D0_CProjectileManager_PickTargetHook.cpp
// FUNCTION: 0x006797D0
unsigned int CProjectileManager::PickTargetHook(int result)
{
    FixedArray<int> *p = &hitHooks;
    if (result == 3)
    {
        p = &missHooks;
    }
    else if (result == 4)
    {
        p = &result4Hooks;
    }
    unsigned int count = p->Size();
    if (count == 1)
    {
        return *p->At(0);
    }
    unsigned int idx = (unsigned int)rand() % count;
    return *p->At(idx);
}

// Folded with FixedArray<unsigned int>::Resize (0x007CB2F0).
template <> inline __declspec(noinline) void FixedArray<int>::Resize(unsigned int count)
{
    if (count > 0)
    {
        int *dst = new int[count]();
        unsigned int n = this->count;
        if (count < this->count)
            n = count;
        unsigned int i = 0;
        if (n > 0)
        {
            do
            {
                dst[i] = Data()[i];
                ++i;
            } while (i < n);
        }
        ::operator delete(data);
        data = dst;
        this->count = count;
    }
    else
    {
        Free();
    }
}

// From src/Game/0x00679840_CProjectileManager_InitTargetHookTables.cpp
// FUNCTION: 0x00679840
void CProjectileManager::InitTargetHookTables()
{
    hitHooks.Resize(10);
    *hitHooks.At(0) = 1;
    *hitHooks.At(1) = 8;
    *hitHooks.At(2) = 9;
    *hitHooks.At(3) = 4;
    *hitHooks.At(4) = 10;
    *hitHooks.At(5) = 0xe;
    *hitHooks.At(6) = 0xb;
    *hitHooks.At(7) = 0xf;
    *hitHooks.At(8) = 0x12;
    *hitHooks.At(9) = 0x15;
    missHooks.Resize(1);
    *missHooks.At(0) = 5;
    result4Hooks.Resize(2);
    *result4Hooks.At(0) = 5;
    *result4Hooks.At(1) = 6;
}

// From src/Game/0x006799A0_CProjectileManager_RemoveAllProjectiles.cpp
// FUNCTION: 0x006799A0
void CProjectileManager::RemoveAllProjectiles()
{
    ActiveCursor r;
    ECBase::ECList<unsigned int> *list = &active;
    unsigned int *p = list->GetFirst(&r);
    unsigned int id = *p;
    while (r.second == 1)
    {
        p = list->GetNext_0xC(&r);
        unsigned int next = *p;
        this->RemoveProjectile(id);
        id = next;
    }
}

// From
// src/Game/0x00679A00_CProjectileManager_RemoveProjectilesStuckInTarget.cpp
// FUNCTION: 0x00679A00
void CProjectileManager::RemoveProjectilesStuckInTarget(unsigned int targetId)
{
    ActiveCursor r;
    ECBase::ECList<unsigned int> *list = &active;
    unsigned int *p = list->GetFirst(&r);
    unsigned int id = *p;
    while (r.second == 1)
    {
        p = list->GetNext_0xC(&r);
        unsigned int next = *p;
        CProjectile *proj = g_clientExoApp->GetProjectileById(id);
        if (proj != 0 && proj->stuckInTarget && proj->targetId == targetId)
        {
            this->RemoveProjectile(proj->CGameObject_data.Get());
        }
        id = next;
    }
}

// From src/Game/0x00679A90_CProjectileManager_CProjectileManager.cpp
// FUNCTION: 0x00679A90
CProjectileManager::~CProjectileManager()
{
    RemoveAllProjectiles();
}

// From src/Game/0x00679B10_CProjectileManager_StartProjectile.cpp
// FUNCTION: 0x00679B10
void CProjectileManager::StartProjectile(CProjectile *p, CCArea *area)
{
    unsigned int id = p->CGameObject_data.Get();
    if (active.Contains(&id))
    {
        p->Start(area);
        if (p->targetId == -1)
        {
            return;
        }
        if (p->fromAbility)
        {
            int hook = p->GetCastRecord()->targetHook;
            if (hook != 0)
            {
                p->targetHook = hook;
                return;
            }
        }
        int result = p->GetAttackRecord()->result;
        p->targetHook = PickTargetHook(result);
    }
    else
    {
        if (p)
        {
            delete p;
        }
    }
}

// From src/Game/0x00679B90_CProjectileManager_RemoveProjectile.cpp
// FUNCTION: 0x00679B90
void CProjectileManager::RemoveProjectile(unsigned int id)
{
    active.ListRemoveValue(&id);
    if (!loading.VectorContains(id))
    {
        CProjectile *p = g_clientExoApp->GetProjectileById(id);
        if (p)
        {
            delete p;
        }
    }
}

// From src/Game/ProjectileInitTask.cpp
// FUNCTION: 0x00679BE0
int ProjectileInitTask::Execute(float dt)
{
    CProjectileManager *mgr = g_clientExoApp->projectileManager;
    CProjectile *p = this->projectile;
    if (mgr != 0)
    {
        mgr->loading.RemoveValue(p->CGameObject_data.Get());
        g_projectileCache.ReleaseReference(this->projectile->projectileRow);
        mgr->StartProjectile(this->projectile, this->area);
    }
    else
    {
        if (p != 0)
        {
            delete p;
        }
    }
    delete this;
    return 3;
}

// From src/Game/0x00679C80_CProjectileManager_CProjectileManager.cpp
// FUNCTION: 0x00679C80
CProjectileManager::CProjectileManager() : hitHooks(0), missHooks(0), result4Hooks(0), active(0), loading(0)
{
    InitTargetHookTables();
}

template <class T> static __forceinline typename std::list<T>::size_type CallListSize(const std::list<T> *v)
{
    __pragma(inline_depth(0)) typename std::list<T>::size_type n = v->size();
    __pragma(inline_depth(255)) return n;
}

// From src/Game/0x00679D20_CProjectileManager_Update.cpp
// FUNCTION: 0x00679D20
void CProjectileManager::Update(float dt)
{
    ECBase::ECDynArray<unsigned int> doomed(0);
    ECBase::ECList<unsigned int> *list = &active;
    doomed.ReserveIfAboveSize(CallListSize(list));
    ActiveCursor r;
    unsigned int *p = list->GetFirst(&r);
    unsigned int id = *p;
    while (r.second != 0)
    {
        CProjectile *pr = g_clientExoApp->GetProjectileById(id);
        if (pr != 0)
        {
            if (pr->life != 0)
            {
                pr->Update(dt);
            }
            if (pr->life == 2)
            {
                doomed.push_back(id);
            }
        }
        else
        {
            doomed.push_back(id);
        }
        p = list->GetNext_0xC(&r);
        id = *p;
    }
    for (unsigned int i = 0; i < doomed.size(); i = i + 1)
    {
        this->RemoveProjectile(doomed[i]);
    }
}

// From src/Game/0x00679EA0_CProjectileManager_AddProjectile.cpp
// FUNCTION: 0x00679EA0
void CProjectileManager::AddProjectile(CProjectile *projectile, CCArea *area)
{
    if (projectile != 0)
    {
        {
            unsigned int id = projectile->CGameObject_data.Get();
            active.push_back(id);
        }
        const unsigned char synchronousMode = g_clientExoApp->GetGameMode() == 9;
        if (Multithreading::GetCurrentThreadId() == g_graphicsThreadId && synchronousMode == 0)
        {
            {
                unsigned int id = projectile->CGameObject_data.Get();
                loading.push_back(id);
            }
            g_projectileCache.AddReference(projectile->projectileRow);
            ProjectileLoadTask *task = new ProjectileLoadTask(projectile, area);
            Multithreading::ThreadManager::Get()->QueueTask(task, 0);
        }
        else
        {
            projectile->LoadModel();
            StartProjectile(projectile, area);
        }
    }
}

// From src/Core/0x00679FB0_Vector3_Length2D.cpp
// FUNCTION: 0x00679FB0
float Vector3::Length2D(float *v)
{
    __declspec(align(16)) Vector3 t(v[0], v[1], 0.0f);
    return sqrtf(t.Dot(t));
}

// From src/Core/0x0067A000_Math_Vector4f_Distance2D.cpp
// FUNCTION: 0x0067A000
float Math::Vector4f::Distance2D(const Vector4f *a, const Vector4f *b)
{
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 d = _mm_sub_ps(va, vb);
    __declspec(align(16)) float r[4];
    _mm_store_ps(r, d);
    float zero = 0.0f;
    float s = (r[0] * r[0] + r[1] * r[1]) + zero * zero;
    return (float)sqrt(s);
}
