#pragma once
#include "Multithreading/Task.h"

namespace ECResMan
{
class ReadRequest;
class RIMSource;
class RIMLoadTask : public Multithreading::Task
{
  public:
    virtual int Execute(float dt); // override slot 2, matched, 0x004C8520
    RIMLoadTask(RIMSource *source, Multithreading::Task *continuationTask, ReadRequest *continuationStatus);
    RIMSource *source;
    Multithreading::Task *continuationTask;
    ReadRequest *continuationStatus;
};
} // namespace ECResMan
