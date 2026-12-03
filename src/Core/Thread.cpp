#include "Multithreading/ThreadManager.h"
#include "Multithreading/Task.h"
#include "Multithreading/Thread.h"
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)

// From src/Core/0x004E6180_Multithreading_Thread_ThreadProc.cpp
// FUNCTION: 0x004E6180
unsigned int __stdcall Multithreading::Thread::ThreadProc(void *thread)
{
    Multithreading::Thread *t = (Multithreading::Thread *)thread;
    return t->Run();
}

// From src/Core/0x004E6190_Multithreading_Thread_Thread.cpp
// FUNCTION: 0x004E6190
Multithreading::Thread::Thread(unsigned int index, const ECBase::ECString &n, bool firstThread, bool b, bool suspended)
    : name(n), mutex(true, 0)
{
    threadIndex = index;
    unk50 = false;
    finishSignaled = false;
    isFirstThread = firstThread;
    unk53 = b;
    waitingForFinalTask = false;
    self = this;
    threadId = 0;
    threadHandle =
        CreateThread(0, 0, (LPTHREAD_START_ROUTINE)ThreadProc, this, ((suspended == 1 ? 0 : -4) + 4), &threadId);
}

// From src/Core/0x004E6240_Multithreading_Thread_Resume.cpp
// FUNCTION: 0x004E6240
bool Multithreading::Thread::Resume()
{
    if (threadHandle != 0)
        return ResumeThread(threadHandle) != 0xffffffff ? true : false;
    return false;
}

// From src/Core/0x004E6260_Multithreading_Thread_Finish.cpp
// FUNCTION: 0x004E6260
bool Multithreading::Thread::Finish()
{
    Multithreading::ScopedLock lock(&mutex, false);
    while (!lock.Lock(-1))
        ;
    finishSignaled = 1;
    lock.Unlock();
    return true;
}

// From src/Core/0x004E62E0_Multithreading_Thread_WaitForExit.cpp
// FUNCTION: 0x004E62E0
bool Multithreading::Thread::WaitForExit()
{
    DWORD r = WaitForSingleObject(this->threadHandle, 10000);
    if (r == 0)
        return true;
    return false;
}

// From src/Core/0x004E6300_Multithreading_Thread_Thread.cpp
// FUNCTION: 0x004E6300
Multithreading::Thread::~Thread()
{
    Finish();
    if (threadHandle != 0)
        CloseHandle(threadHandle);
}

// From src/Core/0x004E63A0_Multithreading_Thread_Run.cpp
// FUNCTION: 0x004E63A0
int Multithreading::Thread::Run()
{
    ThreadManager *mgr = (ThreadManager *)ThreadManager::Get();
    {
        reinterpret_cast<void(__thiscall *)(ThreadManager *, unsigned int, const char *)>(
            &ThreadManager::SetThreadName)(mgr, 0xffffffff, name.ToNarrow().c_str());
    }
    for (;;)
    {
        Task *waiter = (Task *)mgr->GetNextTask(threadIndex);
        if (mgr->IsShuttingDown())
        {
            if (waiter == 0)
            {
                if (isFirstThread == true)
                {
                    waitingForFinalTask = true;
                    Task *p;
                    do
                    {
                        p = (Task *)mgr->GetNextTask(threadIndex);
                    } while (p == 0);
                    reinterpret_cast<int(__thiscall *)(Task *, float)>((*reinterpret_cast<void ***>(p))[2])(p, 100.0f);
                }
                finishSignaled = true;
                return 0;
            }
        }
        if (waiter != 0)
        {
            if (reinterpret_cast<int(__thiscall *)(Task *, float)>((*reinterpret_cast<void ***>(waiter))[2])(
                    waiter, 1.0f / 60.0f) == 2)
            {
                Task *task = waiter->statusTask;
                ((ThreadManager *)ThreadManager::Get())->QueueTask(waiter, task);
            }
        }
    }
}
