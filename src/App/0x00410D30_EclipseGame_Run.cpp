#include "Eclipse/InitializeTask.h"
// These legacy headers each carry their own version of the task base.
#define Task ThreadManagerTask
#include "Multithreading/ThreadManager.h"
#undef Task
// Retain the canonical Task already supplied by InitializeTask.h.  The
// shutdown header predates shared base-header guards, so guard its base class
// with MSVC's declaration-existence extension while importing ShutdownTask.
#define ADOPT_JOIN_I(a,b) a##b
#define ADOPT_JOIN(a,b) ADOPT_JOIN_I(a,b)
#define ADOPT_TOKEN_0 namespace
#define ADOPT_TOKEN_1 __if_not_exists(Multithreading::Task) { class
#define ADOPT_TOKEN_2 } namespace
#define ADOPT_TOKEN_3 class
#define namespace ADOPT_JOIN(ADOPT_TOKEN_,__COUNTER__)
#define class ADOPT_JOIN(ADOPT_TOKEN_,__COUNTER__)
#include "Eclipse/ShutdownTask.h"
#undef class
#undef namespace
#undef ADOPT_TOKEN_0
#undef ADOPT_TOKEN_1
#undef ADOPT_TOKEN_2
#undef ADOPT_TOKEN_3
#undef ADOPT_JOIN
#undef ADOPT_JOIN_I

inline Eclipse::InitializeTask::InitializeTask() : Multithreading::Task(1) {}

class ECLog {
public:
    void CloseLogFile();
    void SetLogFile(void* name, unsigned char mode, unsigned int codePage);
};

class EngineServices {
public:
    static int Get();
    static ECLog* GetLog();
};

namespace ECFileAccess {
class Aliases {
public:
    const void* Find(const void* name);
    static Aliases* Get();
};
}

class Stub {
public:
    void* AssignWString_0x1C(const void* s);
};

class CClientOptions {
public:
    static void CreateGlobals();
};

class EclipseGame {
public:
    char pad0[0xc4];
    int exitCodeField;
    char pad1[0x1f4 - 0xc8];
    unsigned char field1F4;
    char pad2[0x1f8 - 0x1f5];

    void ProcessCommandLine(void* commandLine, bool applyDirs);
    void ProcessCommandIni();
    void SetUpFileAliases();
    int Run(void* commandLine);
};

// FUNCTION: 0x00410D30
int EclipseGame::Run(void* commandLine)
{
    ProcessCommandLine(commandLine, true);
    CClientOptions::CreateGlobals();
    SetUpFileAliases();
    if (EngineServices::Get() != 0) {
        std::wstring logs(L"LOGS");
        const void* p = ECFileAccess::Aliases::Get()->Find(&logs);
        ((Stub*)EngineServices::GetLog())->AssignWString_0x1C(p);
    }
    if (EngineServices::Get() != 0) {
        std::wstring dragon(L"DragonAge");
        EngineServices::GetLog()->SetLogFile(&dragon, 4, 65000);
    }
    ProcessCommandLine(commandLine, false);
    ProcessCommandIni();
    Multithreading::ThreadManager* tm = (Multithreading::ThreadManager*)Multithreading::ThreadManager::Get();
    unsigned char mode = field1F4;
    tm->Initialize(reinterpret_cast<bool&>(mode));
    Multithreading::ThreadManagerTask* t1 = (Multithreading::ThreadManagerTask*)new Eclipse::InitializeTask();
    tm->QueueTask(t1, 0);
    tm->StartAndWait();
    tm->DrainWorkerQueues();
    tm->ResetEvent();
    Multithreading::ThreadManagerTask* t2 = (Multithreading::ThreadManagerTask*)new Eclipse::ShutdownTask();
    tm->QueueTask(t2, 0);
    tm->WaitEvent();
    tm->StopWorkerThreads();
    if (EngineServices::Get() != 0) {
        EngineServices::GetLog()->CloseLogFile();
    }
    return exitCodeField;
}
