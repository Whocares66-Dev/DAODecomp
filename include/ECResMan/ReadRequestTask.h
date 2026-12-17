#pragma once

#include <stddef.h>
#include "ECBase/ECString.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/Task.h"

template <class T> class ChunkPool;

namespace ECFileAccess
{
class FileAccess;
}

namespace ECResMan
{
class ReadRequest;

class ReadRequestTask : public Multithreading::Task
{
  public:
    ReadRequestTask();             // 0x004E9B20
    virtual ~ReadRequestTask();    // 0x004E9B90
    virtual int Execute(float dt); // 0x004E9E20
    void Init(ECFileAccess::FileAccess *file, int priority, int accessHint, Multithreading::Task *waiter,
              unsigned int poolId, unsigned int limit); // 0x004E9BF0
    void InitWithPath(const ECBase::ECString &path, int priority, int accessHint, Multithreading::Task *waiter,
                      unsigned int poolId, unsigned int limit); // 0x004E9C20
    static ReadRequestTask *CreateForFile(ECFileAccess::FileAccess *file, int priority, int accessHint,
                                          Multithreading::Task *waiter); // 0x004EA310
    static Multithreading::Task *__cdecl CreateForPath(ECBase::ECString *path, int priority, int accessHint,
                                                       Multithreading::Task *waiter); // 0x004EA350
    static ChunkPool<ReadRequestTask> s_taskPool;

    ECFileAccess::FileAccess *file; // +0x18
    ECBase::ECString name;          // +0x1C
    Multithreading::Task *waiter;   // +0x38
    unsigned int poolId;            // +0x3C
    unsigned int limit;             // +0x40 (Init 0x004E9BF0; CreateForFile 0x004EA310 passes GetMaxInt())
    int accessHint;                 // +0x44
};
} // namespace ECResMan
