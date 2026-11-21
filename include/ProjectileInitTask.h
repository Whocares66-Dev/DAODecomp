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

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class ProjectileObj {
public:
    virtual void Release(int flag);
    SmartData::Attribute attr;
    char pad1[0x4a4 - 5];
    unsigned int key;
};

class ProjectileInitTask : public Multithreading::Task {
public:
    ProjectileInitTask(ProjectileObj* projectile, void* area);
    virtual int Execute(float arg);  // override slot 2, matched, 0x00679BE0
    ProjectileObj* projectile;
    void* area;
};


