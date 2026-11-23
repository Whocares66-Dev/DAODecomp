#include "Multithreading/ThreadManager.h"
#include "../../include/CProjectileManager.h"

// The two list walks call the default pair constructor out of line.
template<> std::pair<ProjectileContainers::_Tree_iterator_stub, unsigned char>::pair();
template<> std::pair<ProjectileContainers::_Tree_iterator<unsigned int>, bool>::pair();


__forceinline unsigned int& FixedArrayAt(FixedArray<unsigned int>* a, unsigned int idx)
{
    if (idx >= a->count) {
        return FixedArray<unsigned int>::s_default;
    }
    return a->data[idx];
}

__forceinline unsigned int* FixedSlot(FixedArray<unsigned int>* a, unsigned int idx)
{
    if (idx >= a->count) {
        return &FixedArray<unsigned int>::s_default;
    }
    return a->data + idx;
}


template<class T> __forceinline ProjectileContainers::_Vector_iterator<T>::_Vector_iterator(T* p, ProjectileContainers::vector<T>* owner)
{
    if (!(owner && owner->begin <= p && p <= owner->end)) _invalid_parameter_noinfo();
    container = owner;
    pointer = p;
}

namespace ECBase {
template<class T> class ECDynArray : public ProjectileContainers::vector<T> {
public:
    ECDynArray(unsigned int n) : ProjectileContainers::vector<T>(n) {}
    void ReserveIfAboveSize(unsigned int n);
    static T s_default;
    T& operator[](unsigned int i) {
        if (i >= this->size()) return s_default;
        return ProjectileContainers::vector<T>::operator[](i);
    }
};
}

template<class T> __forceinline T* Fill(T* out, unsigned int count, const T& value)
{
    for (; count > 0; --count, ++out) *out = value;
    return out;
}

__forceinline unsigned int ReadCurrent(const unsigned int* source, unsigned int& current)
{
    unsigned int value = *source;
    current = value;
    return value;
}

#include <stddef.h>
namespace {
typedef CProjectileManager StdLayoutClass0;
typedef char StdOffset0_hitHooks[offsetof(StdLayoutClass0, hitHooks) == 0x4 ? 1 : -1];
typedef char StdOffset0_missHooks[offsetof(StdLayoutClass0, missHooks) == 0xC ? 1 : -1];
typedef char StdOffset0_result4Hooks[offsetof(StdLayoutClass0, result4Hooks) == 0x14 ? 1 : -1];
typedef char StdOffset0_active[offsetof(StdLayoutClass0, active) == 0x1C ? 1 : -1];
typedef char StdOffset0_loading[offsetof(StdLayoutClass0, loading) == 0x2C ? 1 : -1];
}

// From src/Game/0x006797D0_CProjectileManager_PickTargetHook.cpp
// FUNCTION: 0x006797D0
unsigned int CProjectileManager::PickTargetHook(int result)
{
    FixedArray<unsigned int>* p = &hitHooks;
    if (result == 3) {
        p = &missHooks;
    }
    else if (result == 4) {
        p = &result4Hooks;
    }
    unsigned int count = p->count;
    if (count == 1) {
        return FixedArrayAt(p, 0);
    }
    unsigned int idx = (unsigned int)rand() % count;
    return FixedArrayAt(p, idx);
}

// From src/Game/0x00679840_CProjectileManager_InitTargetHookTables.cpp
// FUNCTION: 0x00679840
void CProjectileManager::InitTargetHookTables()
{
    hitHooks.Resize(10);
    *FixedSlot(&hitHooks, 0) = 1;
    *FixedSlot(&hitHooks, 1) = 8;
    *FixedSlot(&hitHooks, 2) = 9;
    *FixedSlot(&hitHooks, 3) = 4;
    *FixedSlot(&hitHooks, 4) = 10;
    *FixedSlot(&hitHooks, 5) = 0xe;
    *FixedSlot(&hitHooks, 6) = 0xb;
    *FixedSlot(&hitHooks, 7) = 0xf;
    *FixedSlot(&hitHooks, 8) = 0x12;
    *FixedSlot(&hitHooks, 9) = 0x15;
    missHooks.Resize(1);
    *FixedSlot(&missHooks, 0) = 5;
    result4Hooks.Resize(2);
    *FixedSlot(&result4Hooks, 0) = 5;
    *FixedSlot(&result4Hooks, 1) = 6;
}

// From src/Game/0x006799A0_CProjectileManager_RemoveAllProjectiles.cpp
// FUNCTION: 0x006799A0
void CProjectileManager::RemoveAllProjectiles()
{
    std::pair<ProjectileContainers::_Tree_iterator_stub, unsigned char> r;
    ECBase::ECList<unsigned int>* list = &active;
    unsigned int* p = list->ListFrontOrDefault(&r);
    unsigned int id = *p;
    while (r.second == 1) {
        p = list->GetNext_0xC(&r);
        unsigned int next = *p;
        this->RemoveProjectile(id);
        id = next;
    }
}

// From src/Game/0x00679A00_CProjectileManager_RemoveProjectilesStuckInTarget.cpp
// FUNCTION: 0x00679A00
void CProjectileManager::RemoveProjectilesStuckInTarget(unsigned int targetId)
{
    std::pair<ProjectileContainers::_Tree_iterator_stub, unsigned char> r;
    ECBase::ECList<unsigned int>* list = &active;
    unsigned int* p = list->ListFrontOrDefault(&r);
    unsigned int id = *p;
    while (r.second == 1) {
        p = list->GetNext_0xC(&r);
        unsigned int next = *p;
        CProjectile* proj = g_clientExoApp->GetProjectileById(id);
        if (proj != 0 && proj->flag441 != 0 && proj->field4c0 == targetId) {
            this->RemoveProjectile(proj->objectId.Get());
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
void CProjectileManager::StartProjectile(void* projectile, void* arg)
{
    CProjectile* p = (CProjectile*)projectile;
    unsigned int id = (unsigned int)p->objectId.Get();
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

// From src/Game/0x00679B90_CProjectileManager_RemoveProjectile.cpp
// FUNCTION: 0x00679B90
void CProjectileManager::RemoveProjectile(unsigned int id)
{
    active.ListRemoveValue(&id);
    if (!loading.VectorContains(&id)) {
        CProjectile* p = g_clientExoApp->GetProjectileById(id);
        if (p) {
            id = 1;
            delete p;
        }
    }
}

// From src/Game/0x00679C80_CProjectileManager_CProjectileManager.cpp
// FUNCTION: 0x00679C80
CProjectileManager::CProjectileManager()
    : hitHooks(0), missHooks(0), result4Hooks(0), active(0), loading(0)
{
    InitTargetHookTables();
}

// From src/Game/0x00679D20_CProjectileManager_Update.cpp
// FUNCTION: 0x00679D20
void CProjectileManager::Update(float dt)
{
    ECBase::ECDynArray<unsigned int> doomed(0);
    ECBase::ECList<unsigned int>* list = &active;
    doomed.ReserveIfAboveSize(list->GetDword_0x8());
    std::pair<ProjectileContainers::_Tree_iterator<unsigned int>, bool> r;
    unsigned int* p = list->ListFrontOrDefault(&r);
    unsigned int cur;
    unsigned int id = ReadCurrent(p, cur);
    while (r.second != 0) {
        CProjectile* __restrict pr = g_clientExoApp->GetProjectileById(id);
        if (pr != 0) {
            if (pr->state != 0) {
                pr->Update(dt);
            }
            if (pr->state == 2) {
                doomed.push_back(&cur);
            }
        }
        else {
            if (doomed.size() < doomed.capacity()) {
                doomed.end = Fill(doomed.end, 1, id);
            } else {
                unsigned int* where = doomed.end;
                doomed.insert(ProjectileContainers::_Vector_iterator<unsigned int>(where, &doomed), cur);
            }
        }
        p = list->GetNext_0xC(&r);
        id = *p;
        cur = id;
    }
    for (unsigned int i = 0;
         i < doomed.size();
         i = i + 1) {
        this->RemoveProjectile(doomed[i]);
    }
}

// From src/Game/0x00679EA0_CProjectileManager_AddProjectile.cpp
// FUNCTION: 0x00679EA0
void CProjectileManager::AddProjectile(CProjectile* projectile, CCArea* area)
{
    if (projectile != 0) {
        unsigned int id = projectile->objectId.Get();
        active.push_back(id);
        const unsigned char synchronousMode = g_clientExoApp->GetGameMode() == 9;
        if (Multithreading::GetCurrentThreadId() == g_graphicsThreadId && synchronousMode == 0) {
            id = projectile->objectId.Get();
            loading.push_back(id);
            g_projectileCache.AddReference(projectile->projectileRow);
            ProjectileLoadTask* task = new ProjectileLoadTask(projectile, area);
            Multithreading::ThreadManager::Get()->QueueTask(task, 0);
        }
        else {
            projectile->LoadModel();
            StartProjectile(projectile, area);
        }
    }
}
