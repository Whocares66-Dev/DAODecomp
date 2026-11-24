#pragma once

#include "VC8StringOperations.h"

#include "Multithreading/Task.h"

class LoadModuleResourcesTask : public Multithreading::Task {
public:
    LoadModuleResourcesTask(const std::wstring& name);
    virtual ~LoadModuleResourcesTask();
    virtual int Execute(float dt);
    std::wstring moduleName;
};


