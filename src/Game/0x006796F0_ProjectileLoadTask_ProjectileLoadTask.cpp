// Candidate for 0x006796F0 ProjectileLoadTask::ProjectileLoadTask.

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    int unk04[5];
};
}

class ProjectileLoadTask : public Multithreading::Task {
public:
    ProjectileLoadTask(void* projectile, void* arg);
    virtual int Execute(float arg);
    void* projectile;
    void* area;
};

// FUNCTION: 0x006796F0
ProjectileLoadTask::ProjectileLoadTask(void* projectile, void* arg)
    : Multithreading::Task(5)
{
    this->projectile = projectile;
    this->area = arg;
}
