#pragma once

#include <windows.h>
#include <ECBase/ECString.h>
#include <Multithreading/Mutex.h>

namespace Multithreading
{
class Thread
{
  public:
    virtual ~Thread(); // slot 0, 0x004E6380
    virtual int Run(); // new slot 1, matched, 0x004E63A0
    static unsigned int __stdcall ThreadProc(Multithreading::Thread *thread);
    Thread(unsigned int index, const ECBase::ECString &n, bool firstThread, bool b, bool suspended);
    bool Resume();
    bool Finish();
    bool WaitForExit();
    HANDLE threadHandle;      // +0x4
    DWORD threadId;           // +0x8
    ECBase::ECString name;    // +0xC
    Mutex mutex;              // +0x28
    Thread *self;             // +0x48
    unsigned int threadIndex; // +0x4C
    bool unk50;               // +0x50
    bool finishSignaled;      // +0x51
    bool isFirstThread;       // +0x52
    bool unk53;               // +0x53
    bool waitingForFinalTask; // +0x54
};
} // namespace Multithreading

// Free functions defined in Thread.cpp, declared here once for all users.
namespace Multithreading
{
void Yield();
} // namespace Multithreading
