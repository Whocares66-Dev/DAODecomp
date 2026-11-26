#pragma once

#include <stddef.h>
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"
#include "ECResMan/ReadRequestTask.h"

namespace ECResMan {
class TaskPool {
public:
    void Release(unsigned int* taskRef);      // 0x004E9CB0
    void ReleaseAll();                        // 0x004E9DD0
    ~TaskPool();                              // 0x004E9FD0
    TaskPool(unsigned int initialCount);      // 0x004EA220
    bool Grow(unsigned int count);            // 0x004EA080
    void* Acquire();                          // 0x004EA130
    ReadRequestTask* NewReadRequestTask();    // 0x004EA2B0

    ECBase::ECDynArray<void*> unk00;          // +0x00
    ECBase::ECDynArray<unsigned int> unk10;   // +0x10
    unsigned int unk20;                       // +0x20
    Multithreading::Mutex mutex24;            // +0x24
};

typedef char TaskPool_unk00_at_0x00[offsetof(TaskPool, unk00) == 0x00 ? 1 : -1];
typedef char TaskPool_unk10_at_0x10[offsetof(TaskPool, unk10) == 0x10 ? 1 : -1];
typedef char TaskPool_unk20_at_0x20[offsetof(TaskPool, unk20) == 0x20 ? 1 : -1];
typedef char TaskPool_mutex24_at_0x24[offsetof(TaskPool, mutex24) == 0x24 ? 1 : -1];
typedef char TaskPool_size_must_be_0x44[sizeof(TaskPool) == 0x44 ? 1 : -1];
}

