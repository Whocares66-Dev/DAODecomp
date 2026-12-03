#include "Eclipse/InitializeTask.h"

#include "Multithreading/ThreadManager.h"

#include "Eclipse/UpdateTask.h"

#include "ECLog.h"
#include "EclipseGame.h"
#include "EngineServices.h"
#include "Eclipse/IPlatform.h"

#include "Stub.h"

bool IsLogSuppressed();

inline Eclipse::InitializeTask::InitializeTask() : Multithreading::Task(1)
{
}

// From src/App/0x004027A0_Eclipse_InitializeTask_GetName.cpp
// FUNCTION: 0x004027A0
const wchar_t *Eclipse::InitializeTask::GetName()
{
    return L"InitializeTask";
}

// From src/App/0x00410BF0_Eclipse_InitializeTask_Execute.cpp
// FUNCTION: 0x00410BF0
int Eclipse::InitializeTask::Execute(float dt)
{
    int result;
    if (EclipseGame::Get()->Initialize() == true)
    {
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\ECWinApp.cpp", 0xc69, 0x16,
                       L"Initialize - Initialization Complete");
        Multithreading::Task *task = new Eclipse::UpdateTask();
        reinterpret_cast<Multithreading::ThreadManager *>(Multithreading::ThreadManager::Get())->QueueTask(task, 0);
        EclipseGame *game = EclipseGame::Get();
        game->platform->ShowMainWindow();
        EclipseGame::Get()->isInitialized = 1;
        result = 3;
    }
    else
    {
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\ECWinApp.cpp", 0xc75, 0,
                       L"Failed to Initialize Eclipse");
        reinterpret_cast<Multithreading::ThreadManager *>(Multithreading::ThreadManager::Get())->RequestShutdown();
        result = 5;
    }
    delete (Multithreading::Task *)this;
    return result;
}
