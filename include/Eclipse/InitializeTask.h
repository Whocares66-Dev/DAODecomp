#pragma once
#include "Multithreading/Task.h"

namespace Eclipse
{
class InitializeTask : public Multithreading::Task
{
  public:
    InitializeTask() : Multithreading::Task(1)
    {
    }
    virtual int Execute(float dt);    // override slot 2, matched, 0x00410BF0
    virtual const wchar_t *GetName(); // new slot 5, matched, 0x004027A0
};
} // namespace Eclipse
