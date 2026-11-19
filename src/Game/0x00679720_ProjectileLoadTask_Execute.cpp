namespace Multithreading {

class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(void* task, void* waiter);
};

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

class ProjectileLoadTask : public Multithreading::Task {
public:
    virtual int Execute(float arg);
    CProjectile* projectile;
    void* area;
};

// FUNCTION: 0x00679720
int ProjectileLoadTask::Execute(float arg)
{
    this->projectile->LoadModel();
    ProjectileInitTask* init = new ProjectileInitTask(this->projectile, this->area);
    Multithreading::ThreadManager::Get()->QueueTask(init, 0);
    delete (Multithreading::Task*)this;
    return 3;
}
