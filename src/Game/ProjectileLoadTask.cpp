#include "../../include/ProjectileLoadTask.h"

namespace Multithreading {
class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(void* task, void* waiter);
};
}

class CProjectile {
public:
    void LoadModel();
};

class ProjectileInitTask : public Multithreading::Task {
public:
    ProjectileInitTask(void* projectile, void* area) : Multithreading::Task(1) {
        this->projectile = projectile;
        this->area = area;
    }
    virtual int Execute(float arg);
    void* projectile;
    void* area;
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
    ProjectileInitTask* init = new ProjectileInitTask(this->projectile, this->area);
    Multithreading::ThreadManager::Get()->QueueTask(init, 0);
    delete (Multithreading::Task*)this;
    return 3;
}

