#include "../../include/Eclipse/UpdateTask.h"
// The manager header also declares a shorter Task used by its queue API.
#define Task ThreadManagerQueueTask
#include "Multithreading/ThreadManager.h"  // verified class header (tools/adopt.py)
#undef Task

namespace Eclipse {
class EclipseGame {
public:
    static EclipseGame* Get();
    bool Update();
};
}

// From src/App/0x00402790_Eclipse_UpdateTask_GetName.cpp
// FUNCTION: 0x00402790
const char* Eclipse::UpdateTask::GetName()
{
    return "R";
}

// From src/App/0x00413310_Eclipse_UpdateTask_Execute.cpp
// FUNCTION: 0x00413310
int Eclipse::UpdateTask::Execute(float step)
{
    if (reinterpret_cast<Multithreading::ThreadManager*>(Multithreading::ThreadManager::Get())->IsShuttingDown()) {
        return 4;
    }
    int result;
    if (this->flag18 == 1) {
        result = 4;
        delete this;
    } else {
        result = 2;
        bool updated = Eclipse::EclipseGame::Get()->Update();
        this->flag18 = updated ? 0 : 1;
    }
    return result;
}

Eclipse::UpdateTask* CreateUpdateTaskForVtable() { return new Eclipse::UpdateTask; }
