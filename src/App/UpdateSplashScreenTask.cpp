#include "../../include/UpdateSplashScreenTask.h"

namespace Multithreading {
class ThreadManager {
public:
    static ThreadManager* Get();
    bool IsShuttingDown();
};
}

extern unsigned char g_splashScreenActive;

// From src/App/0x00401ED0_UpdateSplashScreenTask_Execute.cpp
// FUNCTION: 0x00401ED0
int UpdateSplashScreenTask::Execute(float dt)
{
    this->splash->Slot5();
    while (g_splashScreenActive != 0) {
        Multithreading::ThreadManager* tm = Multithreading::ThreadManager::Get();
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

