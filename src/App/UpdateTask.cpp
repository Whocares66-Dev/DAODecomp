#include "PCH/AppPCH.h"
#include "Eclipse/UpdateTask.h"
#include "Multithreading/ThreadManager.h"
#include "EclipseGame.h"

// From src/App/0x00413310_Eclipse_UpdateTask_Execute.cpp
// FUNCTION: 0x00413310
int Eclipse::UpdateTask::Execute(float step)
{
    if (reinterpret_cast<Multithreading::ThreadManager *>(Multithreading::ThreadManager::Get())->IsShuttingDown())
    {
        return 4;
    }
    int result;
    if (this->flag18 == 1)
    {
        result = 4;
        delete this;
    }
    else
    {
        result = 2;
        bool updated = EclipseGame::Get()->Update();
        this->flag18 = updated ? 0 : 1;
    }
    return result;
}
