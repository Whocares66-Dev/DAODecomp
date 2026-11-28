#include "Multithreading/ThreadManager.h"
#include "Multithreading/Task.h"
#include "Multithreading/Thread.h"
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)

template <> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t> &);
template <> std::basic_string<wchar_t>::~basic_string();
struct ThreadName
{
    std::string FUN_004C3AE0();
};

// From src/Core/0x004E6180_Multithreading_Thread_ThreadProc.cpp
// FUNCTION: 0x004E6180
unsigned int __stdcall Multithreading::Thread::ThreadProc(void *thread)
{
    Multithreading::Thread *t = (Multithreading::Thread *)thread;
    return t->Run();
}

// From src/Core/0x004E6190_Multithreading_Thread_Thread.cpp
// FUNCTION: 0x004E6190
Multithreading::Thread::Thread(unsigned int mask, const std::wstring &n, bool a, bool b, bool suspended)
    : name(n), mutex(true, 0)
{
    unk4C = mask;
    unk50 = false;
    unk51 = false;
    unk52 = a;
    unk53 = b;
    unk54 = false;
    unk48 = this;
    unk8 = 0;
    unk4 = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)ThreadProc, this, ((suspended == 1 ? 0 : -4) + 4), &unk8);
}

// From src/Core/0x004E6240_Multithreading_Thread_Resume.cpp
// FUNCTION: 0x004E6240
bool Multithreading::Thread::Resume()
{
    if (unk4 != 0)
        return ResumeThread(unk4) != 0xffffffff ? true : false;
    return false;
}

// From src/Core/0x004E6260_Multithreading_Thread_Finish.cpp
// FUNCTION: 0x004E6260
bool Multithreading::Thread::Finish()
{
    Multithreading::ScopedLock lock(&mutex, false);
    while (!lock.Lock(-1))
        ;
    unk51 = 1;
    lock.Unlock();
    return true;
}

// From src/Core/0x004E62E0_Multithreading_Thread_WaitForExit.cpp
// FUNCTION: 0x004E62E0
bool Multithreading::Thread::WaitForExit()
{
    DWORD r = WaitForSingleObject(this->unk4, 10000);
    if (r == 0)
        return true;
    return false;
}

// From src/Core/0x004E6300_Multithreading_Thread_Thread.cpp
// FUNCTION: 0x004E6300
Multithreading::Thread::~Thread()
{
    Finish();
    if (unk4 != 0)
        CloseHandle(unk4);
}

// From src/Core/0x004E63A0_Multithreading_Thread_Run.cpp
// FUNCTION: 0x004E63A0
int Multithreading::Thread::Run()
{
    ThreadManager *mgr = (ThreadManager *)ThreadManager::Get();
    {
        reinterpret_cast<void(__thiscall *)(ThreadManager *, unsigned int, const char *)>(
            &ThreadManager::SetThreadName)(mgr, 0xffffffff,
                                           reinterpret_cast<ThreadName *>(&name)->FUN_004C3AE0().c_str());
    }
    for (;;)
    {
        Task *waiter = (Task *)mgr->GetNextTask(unk4C);
        if (mgr->IsShuttingDown())
        {
            if (waiter == 0)
            {
                if (unk52 == true)
                {
                    unk54 = true;
                    Task *p;
                    do
                    {
                        p = (Task *)mgr->GetNextTask(unk4C);
                    } while (p == 0);
                    reinterpret_cast<int(__thiscall *)(Task *, float)>((*reinterpret_cast<void ***>(p))[2])(p, 100.0f);
                }
                unk51 = true;
                return 0;
            }
        }
        if (waiter != 0)
        {
            if (reinterpret_cast<int(__thiscall *)(Task *, float)>((*reinterpret_cast<void ***>(waiter))[2])(
                    waiter, 1.0f / 60.0f) == 2)
            {
                Task *task = waiter->unk8;
                ((ThreadManager *)ThreadManager::Get())->QueueTask(waiter, task);
            }
        }
    }
}
