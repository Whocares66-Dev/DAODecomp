#pragma once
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
namespace Multithreading {
class ThreadManager {
public:
    ThreadManager();
    virtual ~ThreadManager();
    virtual void* GetNextTask(unsigned int threadIndex);
    virtual void Initialize(bool singleThreaded) = 0;
    virtual bool IsMultithreaded();
    static void __stdcall SetThreadName(unsigned int id, const char* name);
    void* CreateThread(const wchar_t* name, int pooled, int kind, int unknown);
    ECBase::ECDynArray<Thread*> threads;
    char pad1[0x10];
    int unk24;
    char pad2[0x8];
    int unk30;
    char pad3[0xc];
    int unk40;
    char pad4[0x24];
};
}
namespace Eclipse {
class DAThreadManager : public Multithreading::ThreadManager {
public:
    DAThreadManager();
    virtual ~DAThreadManager();
    virtual void Initialize(bool singleThreaded);
    virtual bool IsMultithreaded();
    union { bool unk68; bool f; };
};
}
