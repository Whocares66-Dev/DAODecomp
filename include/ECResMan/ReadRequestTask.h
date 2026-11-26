#pragma once

#include <stddef.h>
#include "ECBase/ECString.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/Task.h"

namespace ECFileAccess {
class FileAccess;
}

namespace ECResMan {
class ReadRequest;
class TaskPool;

class ReadRequestTask : public Multithreading::Task {
public:
    ReadRequestTask();                                                                                 // 0x004E9B20
    virtual ~ReadRequestTask();                                                                        // 0x004E9B90
    virtual int Execute(float param_1);                                                                // 0x004E9E20
    void Init(void* file, int a1, int a2, int a3, unsigned int a4, unsigned int a5);                   // 0x004E9BF0
    void InitWithPath(const ECBase::ECString& path, int a1, int a2, int a3, unsigned int a4, unsigned int a5);  // 0x004E9C20
    static void* CreateForFile(void* file, int a, int b, int c);                                       // 0x004EA310
    static void* __cdecl CreateForPath(void* path, int a, int b, int c);                               // 0x004EA350
    static TaskPool s_taskPool;

    union { void* unk18; ECFileAccess::FileAccess* file; };                                            // +0x18
    ECBase::ECString name;                                                                             // +0x1C
    union { int unk38; Multithreading::Task* waiter; };                                                // +0x38
    union { unsigned int unk3C; unsigned int poolId; };                                                // +0x3C
    unsigned int unk40;                                                                                // +0x40
    int unk44;                                                                                         // +0x44
};

typedef char ReadRequestTask_file_at_0x18[offsetof(ReadRequestTask, file) == 0x18 ? 1 : -1];
typedef char ReadRequestTask_name_at_0x1C[offsetof(ReadRequestTask, name) == 0x1C ? 1 : -1];
typedef char ReadRequestTask_waiter_at_0x38[offsetof(ReadRequestTask, waiter) == 0x38 ? 1 : -1];
typedef char ReadRequestTask_poolId_at_0x3C[offsetof(ReadRequestTask, poolId) == 0x3C ? 1 : -1];
typedef char ReadRequestTask_unk40_at_0x40[offsetof(ReadRequestTask, unk40) == 0x40 ? 1 : -1];
typedef char ReadRequestTask_unk44_at_0x44[offsetof(ReadRequestTask, unk44) == 0x44 ? 1 : -1];
typedef char ReadRequestTask_size_must_be_0x48[sizeof(ReadRequestTask) == 0x48 ? 1 : -1];
}
