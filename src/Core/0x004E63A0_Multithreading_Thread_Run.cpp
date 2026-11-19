#include <windows.h>

namespace std {
class string {
public:
    int unk0;
    char* ptr;
    int pad[3];
    unsigned size;
    unsigned cap;
    const char* c_str() const { return cap >= 16 ? ptr : (const char*)&ptr; }
    ~string() { _Tidy(); }
    void _Tidy() {
        if (cap >= 16) operator delete(ptr);
        cap = 15;
        size = 0;
        *(char*)&ptr = 0;
    }
};

class wstring {
public:
    int pad[7];
    wstring(const wstring& o);
    ~wstring();
    string FUN_004C3AE0();
};
}

namespace Multithreading {
class Mutex {
public:
    int pad[8];
    Mutex(bool recursive, int unused);
    ~Mutex();
};

class Task {
public:
    virtual ~Task();
    virtual void Slot1();
    virtual int Execute(float dt);
    int unk4;
    Task* unk8;
};

class ThreadManager {
public:
    virtual ~ThreadManager();
    virtual Task* GetNextTask(unsigned mask);
    static ThreadManager* Get();
    void SetThreadName(unsigned threadId, const char* name);
    bool IsShuttingDown();
    bool QueueTask(Task* waiter, Task* task);
};

class Thread {
public:
    virtual ~Thread();
    virtual int Run();
    HANDLE unk4;
    DWORD unk8;
    std::wstring name;       // +0x0c
    Mutex mutex;             // +0x28
    void* unk48;
    unsigned int unk4C;
    bool unk50;
    bool unk51;
    bool unk52;
    bool unk53;
    bool unk54;
};
}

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
