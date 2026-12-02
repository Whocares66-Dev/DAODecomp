#pragma once
#include "Command.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/ScopedLock.h"
#include <new>

// The command records: blocks of 0x14-byte Commands (blocks), the records
// handed out (records, the first usedCount in use), guarded by a mutex; 0x44
// bytes (structs.csv). The constructor 0x00746490 builds both arrays with
// ECDynArray(unsigned int) 0x005D27A0 and AddBlock 0x006744E0 files each new
// block of count * 0x14 bytes in blocks.
class CommandPool
{
  public:
    __declspec(noalias) void Release(unsigned int *param_1);
    void Release(void *command);
    __declspec(noalias) void ReleaseCommand(void *command);     // 0x0066E3A0: __thiscall, ecx unused (callers
                                                                // pass an unrelated receiver), ret 4
    __declspec(noalias) void ReleaseCommand(Command **command); // 0x0066E3A0
    bool AddBlock(unsigned int count);
    void *TakeFreeCommand();
    void *AllocateCommand();
    void ReleaseQueue(void *listQueue);
    void ReleaseAll();
    ~CommandPool();
    CommandPool(unsigned int initialBlocks);
    Command *New();
    ECBase::ECDynArray<void *> blocks;     // +0x00
    ECBase::ECDynArray<Command *> records; // +0x10
    unsigned int usedCount;                // +0x20
    Multithreading::Mutex mutex;           // +0x24
};
