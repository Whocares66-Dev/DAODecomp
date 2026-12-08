#pragma once
#include "Multithreading/Task.h"

namespace ECResMan
{
class ReadRequest;
class RIMLoadTask : public Multithreading::Task
{
  public:
    virtual int Execute(float dt); // override slot 2, matched, 0x004C8520
    RIMLoadTask(void *source, Multithreading::Task * a, ReadRequest *b);
    void *source;
    Multithreading::Task * a;
    ReadRequest *b;
};
} // namespace ECResMan
