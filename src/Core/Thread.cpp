#include "../../include/Multithreading/Thread.h"

namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    bool Unlock();
    int pad0[2];
};
}

namespace Multithreading {
class Task {
public:
    virtual ~Task();
    virtual void Slot1();
    virtual int Execute(float dt);
    int unk4;
    Task* unk8;
};
}

namespace Multithreading {
class ThreadManager {
public:
    virtual ~ThreadManager();
    virtual Task* GetNextTask(unsigned mask);
    static ThreadManager* Get();
    void SetThreadName(unsigned threadId, const char* name);
    bool IsShuttingDown();
    bool QueueTask(Task* waiter, Task* task);
};
}

// From src/Core/0x004E6180_Multithreading_Thread_ThreadProc.cpp
// FUNCTION: 0x004E6180
unsigned int __stdcall Multithreading::Thread::ThreadProc(void* thread)
{
    Multithreading::Thread* t = (Multithreading::Thread*)thread;
    return t->Run();
}

// From src/Core/0x004E6190_Multithreading_Thread_Thread.cpp
// FUNCTION: 0x004E6190
Multithreading::Thread::Thread(unsigned int mask, const std::wstring& n, bool a, bool b, bool suspended)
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
    unk4 = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)ThreadProc, this,
                        ((suspended == 1 ? 0 : -4) + 4), &unk8);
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
    if (r == 0) return true;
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
    ThreadManager* mgr = ThreadManager::Get();
    {
        mgr->SetThreadName(0xffffffff, name.FUN_004C3AE0().c_str());
    }
    for (;;) {
        Task* waiter = mgr->GetNextTask(unk4C);
        if (mgr->IsShuttingDown()) {
            if (waiter == 0) {
                if (unk52 == true) {
                    unk54 = true;
                    Task* p;
                    do {
                        p = mgr->GetNextTask(unk4C);
                    } while (p == 0);
                    p->Execute(100.0f);
                }
                unk51 = true;
                return 0;
            }
        }
        if (waiter != 0) {
            if (waiter->Execute(1.0f / 60.0f) == 2) {
                Task* task = waiter->unk8;
                ThreadManager::Get()->QueueTask(waiter, task);
            }
        }
    }
}

