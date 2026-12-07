#pragma once
#include "Multithreading/Task.h"
#include "Graphics/IBaseObject.h"

#include <windows.h>

class ModelDeleteTask : public Multithreading::Task
{
  public:
    virtual int Execute(float unused); // override slot 2, matched, 0x00A67AD0
    ModelDeleteTask(Graphics::IBaseObject *m) : Multithreading::Task(1), model(m)
    {
    }
    Graphics::IBaseObject *model;
};
