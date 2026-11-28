#pragma once
#include "Multithreading/Task.h"

class SplashSubobject
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
};

class UpdateSplashScreenTask : public Multithreading::Task
{
  public:
    // inline: 0x0040E8CE calls Task::Task(2), stores the vftable 0x00ADE120, then
    // the splash object at +0x18
    UpdateSplashScreenTask(SplashSubobject *s) : Multithreading::Task(2), splash(s)
    {
    }
    virtual int Execute(float dt); // override slot 2, matched, 0x00401ED0
    SplashSubobject *splash;
};
