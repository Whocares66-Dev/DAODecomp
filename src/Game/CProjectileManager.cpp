// The original translation unit of the object 0x00679670..0x00679FB0 (tools/tu_map.py), functions in exe order.

#include "PCH/GamePCH.h"
#include "CProjectileManager.h"
#include "CProjectile.h"
#include "CClientExoApp.h"
#include "ProjectileCache.h"
#include "ProjectileLoadTask.h"
#include "ProjectileInitTask.h"
#include "Multithreading/ThreadManager.h"
#include <stdlib.h>
#include <stddef.h>
#include "Game/ScriptConstants.h"

extern CClientExoApp *g_clientExoApp;

extern ProjectileCache g_projectileCache;

unsigned int g_graphicsThreadId;

// The exe calls these list and cursor members out of line.
typedef ECBase::ECList<unsigned int>::Cursor ActiveCursor;

template __declspec(noinline) ActiveCursor::pair(); // 0x005389F0

extern template std::list<unsigned int>::size_type std::list<unsigned int>::size() const;         // 0x007B51E0
template __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &value); // 0x00698C30

// FUNCTION: 0x00679670
CProjectile *CProjectileManager::NewProjectile()
{
    return new CProjectile();
}

// 0x006796E0 (folded with the other slot-0 tail calls)
void CProjectileManager::ReleaseProjectile(unsigned int id)
{
    RemoveProjectile(id);
}

// 0x00442940 (folded with the other slot-1 tail calls)
void CProjectileManager::ClearProjectiles()
{
    RemoveAllProjectiles();
}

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

inline ProjectileInitTask::ProjectileInitTask(CProjectile *projectile, CCArea *area)
    : Multithreading::Task(1), projectile(projectile), area(area)
{
}

// FUNCTION: 0x006797D0
unsigned int CProjectileManager::PickTargetHook(int result)
{
    FixedArray<int> *p = &hitHooks;
    if (result == ScriptConst::COMBAT_RESULT_MISS)
    {
        p = &missHooks;
    }
    else if (result == ScriptConst::COMBAT_RESULT_DEATHBLOW)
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

// FUNCTION: 0x00679A90
CProjectileManager::~CProjectileManager()
{
    RemoveAllProjectiles();
}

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

// FUNCTION: 0x00679C80
CProjectileManager::CProjectileManager() : hitHooks(0), missHooks(0), result4Hooks(0), active(0), loading(0)
{
    InitTargetHookTables();
}

// FUNCTION: 0x00679D20
void CProjectileManager::Update(float dt)
{
    ECBase::ECDynArray<unsigned int> doomed(0);
    doomed.ReserveIfAboveSize(active.size());
    ActiveCursor r;
    unsigned int id = *active.GetFirst(&r);
    while (r.second)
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
        id = *active.GetNext_0xC(&r);
    }
    for (unsigned int i = 0; i < doomed.size(); ++i)
    {
        this->RemoveProjectile(doomed[i]);
    }
}

// FUNCTION: 0x00679EA0
void CProjectileManager::AddProjectile(CProjectile *projectile, CCArea *area)
{
    if (projectile != 0)
    {
        {
            unsigned int id = projectile->CGameObject_data.Get();
            active.push_back(id);
        }
        const unsigned char synchronousMode = g_clientExoApp->GetGameMode() == ScriptConst::GM_LOADING;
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
