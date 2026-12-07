#pragma once
#include "Multithreading/Task.h"

namespace ECResMan
{
class RIMLoadTask : public Multithreading::Task
{
  public:
    virtual int Execute(float dt); // override slot 2, matched, 0x004C8520
    RIMLoadTask(void *source, Multithreading::Task * a, int b);
    void *source;
    Multithreading::Task * a;
    int b;
};
} // namespace ECResMan
