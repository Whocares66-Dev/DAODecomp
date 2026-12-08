#pragma once
#include "Multithreading/Task.h"
#include "ECResMan/ResourceSource.h"

namespace ECResMan
{
class DeleteSourceTask : public Multithreading::Task
{
  public:
    DeleteSourceTask(ResourceSource *source);
    virtual int Execute(float unused);
    ResourceSource *source;
};
} // namespace ECResMan
