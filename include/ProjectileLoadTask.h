#pragma once

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual Task* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
    int unk04[5];
};
}

class CProjectile;
class ProjectileLoadTask : public Multithreading::Task {
public:
    ProjectileLoadTask(CProjectile* projectile, void* arg);
    virtual int Execute(float arg);
    CProjectile* projectile;
    void* area;
};
