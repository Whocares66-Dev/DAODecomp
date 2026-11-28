#pragma once
// The task ProjectileLoadTask queues once a projectile's model is loaded
// (vftable 0x00B0D910: Task's slots with Execute 0x00679BE0). Its constructor
// is inline: ProjectileLoadTask::Execute 0x00679720 builds it in place.
#include "Multithreading/Task.h"

class CProjectile;
class CCArea;

class ProjectileInitTask : public Multithreading::Task
{
  public:
    ProjectileInitTask(CProjectile *projectile, CCArea *area)
        : Multithreading::Task(1), projectile(projectile), area(area)
    {
    }
    virtual int Execute(float dt); // slot 2: 0x00679BE0
    CProjectile *projectile;       // +0x18
    CCArea *area;                  // +0x1C
};
