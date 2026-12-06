// The original translation unit of the object 0x00401000..0x00401BD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).
// Not on PCH/CorePCH.h: compiling these headers in the unit makes VC8 emit the std::bad_alloc COMDATs before
// DAThreadManager's constructor; precompiled through `#pragma hdrstop` they follow ~DAThreadManager as in the exe.

#include "Eclipse/DAThreadManager.h"
#include "Multithreading/Thread.h"
#include "ECBase/ECDynArray.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "Graphics.h"
#include "Multithreading/ThreadManager.h"
#include "Multithreading/Task.h"
#include "Multithreading/TaskQueue.h"
#include "Gff4/Template.h"
#undef Yield
#pragma hdrstop

bool IsLogSuppressed();

extern unsigned int g_renderThreadId;

extern unsigned int g_streamingThreadId;

inline Multithreading::TaskQueueVector::TaskQueueVector(unsigned int count) : ECBase::ECDynArray<TaskQueue *>(count)
{
}

__forceinline Multithreading::TaskQueueVector::~TaskQueueVector()
{
}

namespace Multithreading
{
void Yield();

}

extern Multithreading::ThreadManager *g_threadManager;

extern "C" char *__cdecl _strdup(const char *);

void *__cdecl memset(void *, int, unsigned int);

inline Multithreading::TaskQueue *&Multithreading::TaskQueueVector::FirstOrDefault()
{
    if (size() > 0)
        return ElementAt(0);
    return ECBase::ECDynArray<TaskQueue *>::s_default;
}

extern unsigned int g_renderThreadId;

// From src/Core/0x004017D0_Eclipse_DAThreadManager_Initialize.cpp

// From src/Core/0x004010C0_Multithreading_ThreadManager_Create.cpp
// Placed before DAThreadManager::DAThreadManager so VC8's bottom-up call-graph codegen
// emits DAThreadManager ctor/IsMultithreaded/dtor (0x00401000..0x00401030), then
// std::bad_alloc (0x00401040..0x004010A0), then ThreadManager::Create (0x004010C0)
// and DAThreadManager::`scalar deleting destructor' (0x00401130) in exact GOG exe order.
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
Eclipse::DAThreadManager::~DAThreadManager()
{
}

// The object's out-of-range Gff4::Template (0x00C1D050): its dynamic initializer is the exe's first .text$yc entry
// (0x00ACE0C0, ECDynArray<Gff4::Field>(0) on +0x10, atexit 0x00AD51B0), and the instances it pulls in are this
// object's STL COMDATs: _Allocate's std::bad_alloc (0x00401040..0x004010A0), the Gff4::Field vector's
// _Uninit_fill_n, erase and _Buy, and the std::string, std::logic_error and std::length_error members behind
// its _Xlen (0x00401150..0x00401740, 0x004019D0..0x00401B90).
// FUNCTION: 0x00401040 std::bad_alloc::bad_alloc
template Gff4::Template ECBase::ECDynArray<Gff4::Template>::s_default;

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
        unk68 = false;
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
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\DAThreadManager.cpp", 0x84, 0x1f,
                       L"Multi-core system detected. Using multi-threaded renderer.");
    }
    else
    {
        Graphics::SetMultiProcessorMode(false);
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\DAThreadManager.cpp", 0x8b, 0x1f,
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
        ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\DAThreadManager.cpp", 0xad, 0x1f,
                   L"%d core(s) detected, %d worker thread(s) created.", total, workers);
    if (workers == 0)
    {
        queueByKind[0] = 0;
        unk68 = false;
        queueByKind[7] = queueByKind[3];
        return;
    }
    unk68 = true;
    queueByKind[7] = queueByKind[3];
}
} // namespace Eclipse
