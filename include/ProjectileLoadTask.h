#pragma once
#include "Multithreading/Task.h"

class CProjectile;
class CCArea;
class ProjectileLoadTask : public Multithreading::Task
{
  public:
    ProjectileLoadTask(CProjectile *projectile, CCArea *area); // 0x006796F0
    virtual int Execute(float arg);
    CProjectile *projectile;
    CCArea *area;
};
