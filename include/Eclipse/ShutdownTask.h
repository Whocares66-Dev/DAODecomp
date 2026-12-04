#pragma once
#include "Multithreading/Task.h"

namespace Eclipse
{
class ShutdownTask : public Multithreading::Task
{
  public:
    ShutdownTask() : Multithreading::Task(1)
    {
    }
    virtual int Execute(float dt);    // override slot 2, matched, 0x00404F90
    virtual const wchar_t *GetName(); // new slot 5, matched, 0x004027B0
};
} // namespace Eclipse
