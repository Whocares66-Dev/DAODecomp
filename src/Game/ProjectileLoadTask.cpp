#include "../../include/ProjectileLoadTask.h"

// Isolate each header's duplicate Task declaration. Restore the shared name
// at the next declaration so inheritance and queue signatures use the owner type.
#pragma push_macro("Task")
#define Task ProjectileInitHeaderTask
#pragma push_macro("SmartData")
#define SmartData SmartData {} __pragma(pop_macro("Task")) __pragma(pop_macro("SmartData")) namespace SmartData
#include "ProjectileInitTask.h"
#undef SmartData

#pragma push_macro("Task")
#define Task ThreadManagerHeaderTask
#pragma push_macro("TaskPriorityMap")
#define TaskPriorityMap TaskPriorityMap; __pragma(pop_macro("Task")) __pragma(pop_macro("TaskPriorityMap")) class TaskPriorityMap
#include "Multithreading/ThreadManager.h"
#undef TaskPriorityMap

inline ProjectileInitTask::ProjectileInitTask(ProjectileObj* projectile, void* area)
    : Multithreading::Task(1), projectile(projectile), area(area)
{
}

class CProjectile {
public:
    void LoadModel();
};

// From src/Game/0x006796F0_ProjectileLoadTask_ProjectileLoadTask.cpp
// FUNCTION: 0x006796F0
ProjectileLoadTask::ProjectileLoadTask(CProjectile* projectile, void* arg)
    : Multithreading::Task(5)
{
    this->projectile = projectile;
    this->area = arg;
}

// From src/Game/0x00679720_ProjectileLoadTask_Execute.cpp
// FUNCTION: 0x00679720
int ProjectileLoadTask::Execute(float arg)
{
    this->projectile->LoadModel();
    ProjectileInitTask* init = new ProjectileInitTask(reinterpret_cast<ProjectileObj*>(this->projectile), this->area);
    reinterpret_cast<Multithreading::ThreadManager*>(Multithreading::ThreadManager::Get())->QueueTask(init, 0);
    delete (Multithreading::Task*)this;
    return 3;
}

