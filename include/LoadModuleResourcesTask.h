#pragma once

#include "ECBase/ECString.h"

#include "Multithreading/Task.h"

class LoadModuleResourcesTask : public Multithreading::Task
{
  public:
    LoadModuleResourcesTask(const ECBase::ECString &name);
    virtual int Execute(float dt);
    ECBase::ECString moduleName;
};
