#pragma once
#include "Multithreading/Task.h"

namespace ECResMan
{
class DeleteSourceTask : public Multithreading::Task
{
  public:
    DeleteSourceTask(Multithreading::Task *source);
    virtual int Execute(float unused);
    Multithreading::Task *unk18;
};
} // namespace ECResMan
