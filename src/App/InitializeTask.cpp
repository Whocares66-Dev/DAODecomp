#include "../../include/Eclipse/InitializeTask.h"

// Both headers repeat Task. Keep the base from InitializeTask.h in the
// queue signatures and in UpdateTask's inheritance list.
#pragma push_macro("Task")
#define Task ThreadManagerHeaderTask
#pragma push_macro("TaskPriorityMap")
#define TaskPriorityMap TaskPriorityMap; __pragma(pop_macro("Task")) __pragma(pop_macro("TaskPriorityMap")) class TaskPriorityMap
#include <Multithreading/ThreadManager.h>

#pragma push_macro("Task")
#define Task UpdateTaskHeaderTask
#pragma push_macro("Eclipse")
#define Eclipse Eclipse {} __pragma(pop_macro("Task")) __pragma(pop_macro("Eclipse")) namespace Eclipse
// Supply the inline constructor omitted from UpdateTask.h.
#define flag18 flag18; UpdateTask() : Multithreading::Task(1), flag18(0) {}
#include <Eclipse/UpdateTask.h>
#undef flag18

namespace Eclipse {
class PlatformWin32 {
public:
    virtual ~PlatformWin32();
    virtual bool IsWindowActive();
    virtual void CreateMainWindow();
    virtual bool DestroyMainWindow();
    virtual void vf10();
    virtual void CreateSplashScreen();
    virtual bool PumpSplashScreenMessages();
    virtual void DestroySplashScreen();
    virtual int SetForegroundWindow();
    virtual int ShowMainWindow();
};
}

class EclipseGame {
public:
    static EclipseGame* Get();
    bool Initialize();
    char pad0[0xc8];
    Eclipse::PlatformWin32* platform;
    char padCC[0x124];
    unsigned char unk1F0;
};

class Stub { public: static bool ReturnFalse(); };

class ECLog { public: static void Log(ECLog*, const wchar_t*, int, unsigned short, const wchar_t*, ...); };

class EngineServices { public: static int Get(); static ECLog* GetLog(); };

Eclipse::InitializeTask::InitializeTask() : Multithreading::Task(1) {}

// From src/App/0x004027A0_Eclipse_InitializeTask_GetName.cpp
// FUNCTION: 0x004027A0
const char* Eclipse::InitializeTask::GetName()
{
    return "I";
}

// From src/App/0x00410BF0_Eclipse_InitializeTask_Execute.cpp
// FUNCTION: 0x00410BF0
int Eclipse::InitializeTask::Execute(float dt)
{
    int result;
    if (EclipseGame::Get()->Initialize() == true) {
        if (!Stub::ReturnFalse() && EngineServices::Get())
            ECLog::Log(EngineServices::GetLog(), L".\\ECWinApp.cpp", 0xc69, 0x16, L"Initialize - Initialization Complete");
        Multithreading::Task* task = new Eclipse::UpdateTask();
        reinterpret_cast<Multithreading::ThreadManager*>(Multithreading::ThreadManager::Get())->QueueTask(task, 0);
        EclipseGame* game = EclipseGame::Get();
        game->platform->ShowMainWindow();
        EclipseGame::Get()->unk1F0 = 1;
        result = 3;
    } else {
        if (!Stub::ReturnFalse() && EngineServices::Get())
            ECLog::Log(EngineServices::GetLog(), L".\\ECWinApp.cpp", 0xc75, 0, L"Failed to Initialize Eclipse");
        reinterpret_cast<Multithreading::ThreadManager*>(Multithreading::ThreadManager::Get())->RequestShutdown();
        result = 5;
    }
    delete (Multithreading::Task*)this;
    return result;
}

