#pragma once
#include "Multithreading/Task.h"

class CCVisualEffect;

class FinalizeVFXTask : public Multithreading::Task
{
  public:
    FinalizeVFXTask() : Multithreading::Task(0)
    {
    }
    FinalizeVFXTask(CCVisualEffect *h, unsigned int id, bool ok)
        : Multithreading::Task(1), holder(h), ownerId(id), loaded(ok)
    {
    }
    virtual int Execute(float unused); // override slot 2, matched, 0x0079ED50
    CCVisualEffect *holder;
    unsigned int ownerId;
    bool loaded;
};
