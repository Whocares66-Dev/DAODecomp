#include "../../include/Eclipse/DAThreadManager.h"
#include "Multithreading/Thread.h"

namespace ECBase {
template<class T> class ECDynArray { public: T* Back(); };
}

struct ECLog {
    static void Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

struct EngineServices {
    static EngineServices* Get();
    static ECLog* GetLog();
};

namespace Graphics {
void __cdecl SetMultiProcessorMode(bool multiProcessor);
}

namespace Stub {
bool ReturnFalse();
}

extern int g_renderThreadId;

extern int g_streamingThreadId;

// From src/Core/0x00401000_Eclipse_DAThreadManager_DAThreadManager.cpp
// FUNCTION: 0x00401000
Eclipse::DAThreadManager::DAThreadManager() {
    unk68 = 1;
}

// From src/Core/0x00401020_Eclipse_DAThreadManager_IsMultithreaded.cpp
// FUNCTION: 0x00401020
bool Eclipse::DAThreadManager::IsMultithreaded()
{
    return f;
}

// From src/Core/0x00401030_Eclipse_DAThreadManager_DAThreadManager.cpp
// FUNCTION: 0x00401030
Eclipse::DAThreadManager::~DAThreadManager() {
}

// From src/Core/0x004017D0_Eclipse_DAThreadManager_Initialize.cpp
namespace Eclipse {
// FUNCTION: 0x004017D0
void DAThreadManager::Initialize(bool singleThreaded)
{
    SetThreadName(-1, "Eclipse::StartupThread");
    DWORD_PTR processMask, systemMask;
    int cores = 0;
    if (singleThreaded) {
        SetProcessAffinityMask(GetCurrentProcess(), 1);
        cores = 1;
        unk68 = false;
    } else if (GetProcessAffinityMask(GetCurrentProcess(), &processMask, &systemMask) && processMask > 0) {
        do {
            if (processMask & 1)
                ++cores;
            processMask >>= 1;
        } while (processMask);
    }

    int total = cores;
    if (cores > 1) {
        Graphics::SetMultiProcessorMode(true);
        if (!Stub::ReturnFalse() && EngineServices::Get())
            ECLog::Log(EngineServices::GetLog(), L".\\DAThreadManager.cpp", 0x84, 0x1f, L"Multi-core system detected. Using multi-threaded renderer.");
    } else {
        Graphics::SetMultiProcessorMode(false);
        if (!Stub::ReturnFalse() && EngineServices::Get())
            ECLog::Log(EngineServices::GetLog(), L".\\DAThreadManager.cpp", 0x8b, 0x1f, L"Single-core system detected. Using single-threaded renderer.");
    }
    CreateThread(L"DragonAge::Update", false, 1, 0);
    --cores;
    CreateThread(L"DragonAge::Render", false, 2, 0);
    Multithreading::Thread* render = *((ECBase::ECDynArray<Multithreading::Thread*>*)&threads)->Back();
    g_renderThreadId = render->unk8;
    CreateThread(L"DragonAge::Streaming", false, 5, 0);
    Multithreading::Thread* streaming = *((ECBase::ECDynArray<Multithreading::Thread*>*)&threads)->Back();
    g_streamingThreadId = streaming->unk8;
    CreateThread(L"DragonAge::FileIO", false, 3, 0);
    CreateThread(L"DragonAge::Network", false, 4, 0);
    CreateThread(L"DragonAge::StackDump", false, 6, 0);
    int workers = 0;
    if (!singleThreaded) {
        for (; cores > 0; --cores) {
            CreateThread(L"DragonAge::WorkerThread", true, -1, 0);
            ++workers;
        }
    }
    if (!Stub::ReturnFalse() && EngineServices::Get())
        ECLog::Log(EngineServices::GetLog(), L".\\DAThreadManager.cpp", 0xad, 0x1f, L"%d core(s) detected, %d worker thread(s) created.", total, workers);
    if (workers == 0) {
        queueByKind[0] = 0;
        unk68 = false;
        queueByKind[7] = queueByKind[3];
        return;
    }
    unk68 = true;
    queueByKind[7] = queueByKind[3];
}
}
