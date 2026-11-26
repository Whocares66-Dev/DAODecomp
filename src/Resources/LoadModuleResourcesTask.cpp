#include "../../include/LoadModuleResourcesTask.h"

class ModuleResourceManager {
public:
    void LoadModuleResources(ECBase::ECString name, int a, int b, int c);
};

struct ExoApp {
    char pad0[0xc0];
    ModuleResourceManager* resourceManager;
};

extern ExoApp* g_clientExoApp;

// From src/Resources/0x005FBB10_LoadModuleResourcesTask_LoadModuleResourcesTask.cpp
// FUNCTION: 0x005FBB10
LoadModuleResourcesTask::LoadModuleResourcesTask(const ECBase::ECString& name)
    : Multithreading::Task(5)
{
    moduleName = name;
}

// Suppress the destructor's vftable store, retaining constructor emission above.
class __declspec(novtable) LoadModuleResourcesTask;

// From src/Resources/0x005FBB80_LoadModuleResourcesTask_LoadModuleResourcesTask.cpp
// FUNCTION: 0x005FBB80
LoadModuleResourcesTask::~LoadModuleResourcesTask()
{
}

// From src/Resources/0x005FE010_LoadModuleResourcesTask_Execute.cpp
// FUNCTION: 0x005FE010
int LoadModuleResourcesTask::Execute(float dt)
{
    ModuleResourceManager* mgr = g_clientExoApp->resourceManager;
    mgr->LoadModuleResources(moduleName, 0, 0, 0);
    delete this;
    return 3;
}

