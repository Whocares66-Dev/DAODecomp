#include "../../include/UpdateSplashScreenTask.h"
#define Task ThreadManagerTask
#include "Multithreading/ThreadManager.h"  // verified class header (tools/adopt.py)
#undef Task


extern unsigned char g_splashScreenActive;

// From src/App/0x00401ED0_UpdateSplashScreenTask_Execute.cpp
// FUNCTION: 0x00401ED0
int UpdateSplashScreenTask::Execute(float dt)
{
    this->splash->Slot5();
    while (g_splashScreenActive != 0) {
        Multithreading::ThreadManager* tm = (Multithreading::ThreadManager*)Multithreading::ThreadManager::Get();
        if (tm->IsShuttingDown()) {
            break;
        }
        this->splash->Slot6();
    }
    this->splash->Slot7();
    delete (Multithreading::Task*)this;
    return 3;
}
UpdateSplashScreenTask* CreateUpdateSplashScreenTaskForVtable() { return new UpdateSplashScreenTask; }

