// The original translation unit of the object 0x00401000..0x00401BD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Eclipse/DAThreadManager.h"
#include "Multithreading/Thread.h"
#include "ECBase/ECDynArray.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "Graphics.h"
#include "Stub.h"

int g_renderThreadId;

extern int g_streamingThreadId;

#include "Multithreading/ThreadManager.h"
#include "Multithreading/Task.h"
#include "Multithreading/TaskQueue.h"
#undef Yield

// These VC8 instantiations are called out of line by the executable.
template <> std::vector<Multithreading::Thread *>::vector(unsigned int);

template <> void std::vector<Multithreading::Thread *>::_Tidy() throw();

template <> __declspec(noalias) void std::vector<Multithreading::Thread *>::push_back(Multithreading::Thread *const &);

template <> std::vector<Multithreading::TaskQueue *>::vector(unsigned int);

template <> void std::vector<Multithreading::TaskQueue *>::_Tidy() throw();

template <>
__declspec(noalias) void std::vector<Multithreading::TaskQueue *>::push_back(Multithreading::TaskQueue *const &);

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

template <> void std::deque<Multithreading::Task *>::push_back(Multithreading::Task *const &);

template <>
Multithreading::PriorityQueues::mapped_type &Multithreading::PriorityQueues::operator[](const unsigned int &);

extern Multithreading::ThreadManager *g_threadManager;

extern "C" char *__cdecl _strdup(const char *);

struct ThreadNameInfo
{
    unsigned int dwType;
    char *szName;
    unsigned int dwThreadID;
    unsigned int dwFlags;
};

void *__cdecl memset(void *, int, unsigned int);

inline Multithreading::TaskQueue *&Multithreading::TaskQueueVector::FirstOrDefault()
{
    if (size() > 0)
        return ElementAt(0);
    return ECBase::ECDynArray<TaskQueue *>::s_default;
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

// From src/Core/0x004010C0_Multithreading_ThreadManager_Create.cpp
// FUNCTION: 0x004010C0
Multithreading::ThreadManager *Multithreading::ThreadManager::Create()
{
    Eclipse::DAThreadManager *local = new Eclipse::DAThreadManager();
    g_threadManager = local;
    return local;
}

// From src/Core/0x004017D0_Eclipse_DAThreadManager_Initialize.cpp

namespace Eclipse
{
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
        if (!Stub::ReturnFalse() && EngineServices::Get())
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\DAThreadManager.cpp", 0x84, 0x1f,
                       L"Multi-core system detected. Using multi-threaded renderer.");
    }
    else
    {
        Graphics::SetMultiProcessorMode(false);
        if (!Stub::ReturnFalse() && EngineServices::Get())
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
    if (!Stub::ReturnFalse() && EngineServices::Get())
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
