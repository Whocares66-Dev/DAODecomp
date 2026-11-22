#include "../../include/Eclipse/ShutdownTask.h"
// ThreadManager.h has a partial Task declaration; retain the complete base
// from ShutdownTask.h for construction, destruction, and its virtual layout.
#define Task ThreadManagerTaskDeclaration
#include "Multithreading/ThreadManager.h"
#undef Task

namespace D3DDriver {
class D3DDevice {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void* Slot7();
    virtual void Slot8();
};
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual D3DDevice* Slot7();
    static D3DGraphicsDriverManager* Get();
};
}

namespace Eclipse {
class EclipseGame {
public:
    static EclipseGame* Get();
    bool ShutdownSystems();
};
}

// From src/App/0x004027B0_Eclipse_ShutdownTask_GetName.cpp
// FUNCTION: 0x004027B0
const char* Eclipse::ShutdownTask::GetName()
{
    return "S";
}

// From src/App/0x00404F90_Eclipse_ShutdownTask_Execute.cpp
// FUNCTION: 0x00404F90
int Eclipse::ShutdownTask::Execute(float dt)
{
    if (D3DDriver::D3DGraphicsDriverManager::Get() != 0) {
        if (D3DDriver::D3DGraphicsDriverManager::Get()->Slot7() != 0) {
            D3DDriver::D3DGraphicsDriverManager::Get()->Slot7()->Slot8();
        }
    }
    Eclipse::EclipseGame::Get()->ShutdownSystems();
    reinterpret_cast<Multithreading::ThreadManager*>(Multithreading::ThreadManager::Get())->RequestShutdown();
    delete (Multithreading::Task*)this;
    return 3;
}

Eclipse::ShutdownTask* CreateShutdownTaskForVerification() { return new Eclipse::ShutdownTask(); }
