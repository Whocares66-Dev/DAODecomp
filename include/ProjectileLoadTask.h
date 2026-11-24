#pragma once
#include "Multithreading/Task.h"


class CProjectile;
class ProjectileLoadTask : public Multithreading::Task {
public:
    ProjectileLoadTask(CProjectile* projectile, void* arg);
    virtual int Execute(float arg);
    CProjectile* projectile;
    void* area;
};
