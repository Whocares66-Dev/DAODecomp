#pragma once
#include "Multithreading/Task.h"

namespace ECResMan
{
class RIMLoadTask : public Multithreading::Task
{
  public:
    virtual int Execute(float dt); // override slot 2, matched, 0x004C8520
    RIMLoadTask(void *source, int a, int b);
    void *source;
    int a;
    int b;
};
} // namespace ECResMan
