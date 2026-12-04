#include "Eclipse/ShutdownTask.h"
#include "Multithreading/ThreadManager.h"

#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"
#include "EclipseGame.h"

// From src/App/0x004027B0_Eclipse_ShutdownTask_GetName.cpp
// FUNCTION: 0x004027B0
const wchar_t *Eclipse::ShutdownTask::GetName()
{
    return L"ShutdownTask";
}

// From src/App/0x00404F90_Eclipse_ShutdownTask_Execute.cpp
// FUNCTION: 0x00404F90
int Eclipse::ShutdownTask::Execute(float dt)
{
    if (D3DDriver::D3DGraphicsDriverManager::Get() != 0)
    {
        if (D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver() != 0)
        {
            D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->vfunction8();
        }
    }
    EclipseGame::Get()->ShutdownSystems();
    Multithreading::ThreadManager::Get()->RequestShutdown();
    delete (Multithreading::Task *)this;
    return 3;
}

Eclipse::ShutdownTask *CreateShutdownTaskForVerification()
{
    return new Eclipse::ShutdownTask();
}
