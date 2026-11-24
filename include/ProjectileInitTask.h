#pragma once
#include "Multithreading/Task.h"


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


