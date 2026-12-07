#pragma once
#include "Multithreading/Task.h"

#include <windows.h>

class ModelDeleteTask : public Multithreading::Task
{
  public:
    virtual int Execute(float unused); // override slot 2, matched, 0x00A67AD0
    ModelDeleteTask(Multithreading::Task *m) : Multithreading::Task(1), model(m)
    {
    }
    Multithreading::Task *model;
};
