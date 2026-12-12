// The DAThreadManager object spans 0x00401000..0x00401BD0 in GOG.
// VC8 emits the std::bad_alloc COMDATs after ~DAThreadManager with the common headers precompiled.

#include "Eclipse/DAThreadManager.h"
#include "Multithreading/Thread.h"
#include "ECBase/ECDynArray.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "Graphics.h"
// FlatFile::GetTemplate uses the array's default template, initialized by this unit at 0x00ACE0C0.
#include "Gff4/FlatFile.h"
#include "Diagnostics.h"
#undef Yield
#pragma hdrstop

extern unsigned int g_renderThreadId;

extern unsigned int g_streamingThreadId;

extern Multithreading::ThreadManager *g_threadManager;

// FUNCTION: 0x00ACE0C0 `dynamic initializer for 'ECBase::ECDynArray<Gff4::Template>::s_default''
// FUNCTION: 0x00AD51B0 `dynamic atexit destructor for 'ECBase::ECDynArray<Gff4::Template>::s_default''

// VC8 emits this factory after its constructor and the std::bad_alloc COMDATs.
// FUNCTION: 0x004010C0
Multithreading::ThreadManager *Multithreading::ThreadManager::Create()
{
    Eclipse::DAThreadManager *local = new Eclipse::DAThreadManager();
    g_threadManager = local;
    return local;
}

// From src/Core/0x00401000_Eclipse_DAThreadManager_DAThreadManager.cpp
// FUNCTION: 0x00401000
Eclipse::DAThreadManager::DAThreadManager()
{
    multithreaded = 1;
}

// From src/Core/0x00401020_Eclipse_DAThreadManager_IsMultithreaded.cpp
// FUNCTION: 0x00401020
bool Eclipse::DAThreadManager::IsMultithreaded()
{
    return multithreaded;
}

// From src/Core/0x00401030_Eclipse_DAThreadManager_DAThreadManager.cpp
// FUNCTION: 0x00401030
Eclipse::DAThreadManager::~DAThreadManager()
{
}

// FUNCTION: 0x00401040 std::bad_alloc::bad_alloc

namespace Eclipse
{
// FUNCTION: 0x00401740 ECBase::ECDynArray<Multithreading::Thread* >::Back

// FUNCTION: 0x004017D0
void DAThreadManager::Initialize(bool singleThreaded)
{
    SetThreadName(-1, "Eclipse::StartupThread");
    DWORD_PTR processMask, systemMask;
    int cores = 0;
    if (singleThreaded)
    {
        SetProcessAffinityMask(GetCurrentProcess(), 1);
        cores = 1;
        multithreaded = false;
    }
    else if (GetProcessAffinityMask(GetCurrentProcess(), &processMask, &systemMask) && processMask > 0)
    {
        do
        {
            if (processMask & 1)
                ++cores;
            processMask >>= 1;
        } while (processMask);
    }

    int total = cores;
    if (cores > 1)
    {
        Graphics::SetMultiProcessorMode(true);
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log(EngineServices::GetLog(), L".\\DAThreadManager.cpp", 0x84, 0x1f,
                       L"Multi-core system detected. Using multi-threaded renderer.");
    }
    else
    {
        Graphics::SetMultiProcessorMode(false);
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log(EngineServices::GetLog(), L".\\DAThreadManager.cpp", 0x8b, 0x1f,
                       L"Single-core system detected. Using single-threaded renderer.");
    }
    CreateThread(L"DragonAge::Update", false, 1, 0);
    --cores;
    CreateThread(L"DragonAge::Render", false, 2, 0);
    Multithreading::Thread *render = threads.Back();
    g_renderThreadId = render->threadId;
    CreateThread(L"DragonAge::Streaming", false, 5, 0);
    Multithreading::Thread *streaming = threads.Back();
    g_streamingThreadId = streaming->threadId;
    CreateThread(L"DragonAge::FileIO", false, 3, 0);
    CreateThread(L"DragonAge::Network", false, 4, 0);
    CreateThread(L"DragonAge::StackDump", false, 6, 0);
    int workers = 0;
    if (!singleThreaded)
    {
        for (; cores > 0; --cores)
        {
            CreateThread(L"DragonAge::WorkerThread", true, -1, 0);
            ++workers;
        }
    }
    if (!IsLogSuppressed() && EngineServices::Get())
        ECLog::Log(EngineServices::GetLog(), L".\\DAThreadManager.cpp", 0xad, 0x1f,
                   L"%d core(s) detected, %d worker thread(s) created.", total, workers);
    if (workers == 0)
    {
        queueByKind[0] = 0;
        multithreaded = false;
        queueByKind[7] = queueByKind[3];
        return;
    }
    multithreaded = true;
    queueByKind[7] = queueByKind[3];
}

} // namespace Eclipse
