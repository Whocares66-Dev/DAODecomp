#pragma once
#include "Multithreading/Task.h"

namespace ECResMan
{
class DeleteSourceTask : public Multithreading::Task
{
  public:
    DeleteSourceTask(void *source);
    virtual int Execute(float unused);
    void *unk18;
};
} // namespace ECResMan
