#include <windows.h>

namespace Multithreading { struct Thread { int unk0; int unk4; int id; }; }

namespace ECBase {
template<class T> struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* end;
    T* Back();
};
}

struct ECLog {
    static void Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};
struct EngineServices {
    static EngineServices* Get();
    static ECLog* GetLog();
};
namespace Graphics { void __cdecl SetMultiProcessorMode(bool multiProcessor); }
namespace Stub { bool ReturnFalse(); }

extern int g_renderThreadId;
extern int g_streamingThreadId;

namespace Multithreading {
struct ThreadManager {
    static void __stdcall SetThreadName(unsigned int id, const char* name);
    void* CreateThread(const wchar_t* name, int pooled, int kind, int unknown);
    char pad0[4];
    ECBase::ECDynArray<Multithreading::Thread*> threads;
    char pad1[0x10];
    int unk24;
    char pad2[0x8];
    int unk30;
    char pad3[0xc];
    int unk40;
};
}

namespace Eclipse {
struct DAThreadManager : Multithreading::ThreadManager {
    char pad4[0x24];
    bool unk68;
    void Initialize(bool singleThreaded);
};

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
    Multithreading::Thread* render = *threads.Back();
    g_renderThreadId = render->id;
    CreateThread(L"DragonAge::Streaming", false, 5, 0);
    Multithreading::Thread* streaming = *threads.Back();
    g_streamingThreadId = streaming->id;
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
        unk24 = 0;
        unk68 = false;
        unk40 = unk30;
        return;
    }
    unk68 = true;
    unk40 = unk30;
}
}
