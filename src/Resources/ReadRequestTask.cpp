// The original translation unit of the object 0x004E9B20..0x004EA390 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include <limits>
#include "IntLimits.h"
#include "Multithreading/ThreadManager.h"
#include "ECResMan/ReadRequestTask.h"
#include "ChunkPool.h"
#include "ECResMan/ReadRequest.h"
#include "Resource.h"
#include "ECFileAccess/FileAccess.h"
#include "ECMemory/PoolScope.h"

extern const float DAT_00c301f0 = std::numeric_limits<float>::infinity();
extern const double DAT_00c301e8 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00ACEE50 `dynamic initializer for 'ECResMan::ReadRequestTask::s_taskPool''
// FUNCTION: 0x00AD58D0 `dynamic atexit destructor for 'ECResMan::ReadRequestTask::s_taskPool''
ChunkPool<ECResMan::ReadRequestTask> ECResMan::ReadRequestTask::s_taskPool(4);

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0458;

extern const unsigned char DAT_00AF0460;

template __declspec(noinline) void std::vector<ECResMan::ReadRequestTask *>::resize(size_type);

// FUNCTION: 0x004E9B20
ECResMan::ReadRequestTask::ReadRequestTask() : Multithreading::Task(3)
{
    file = 0;
    waiter = 0;
    poolId = 0;
    unk40 = 0;
    accessHint = 2;
}

// FUNCTION: 0x004E9B90
ECResMan::ReadRequestTask::~ReadRequestTask()
{
}

// FUNCTION: 0x004E9BF0
void ECResMan::ReadRequestTask::Init(ECFileAccess::FileAccess *file, int a1, int a2, Multithreading::Task *a3,
                                     unsigned int a4, unsigned int a5)
{
    this->file = file;
    waiter = a3;
    poolId = a4;
    unk40 = a5;
    accessHint = a2;
    queuePriority = a1;
}

// FUNCTION: 0x004E9C20
void ECResMan::ReadRequestTask::InitWithPath(const ECBase::ECString &path, int a1, int a2, Multithreading::Task *a3,
                                             unsigned int a4, unsigned int a5)
{
    file = 0;
    name = path;
    waiter = a3;
    poolId = a4;
    unk40 = a5;
    accessHint = a2;
    queuePriority = a1;
}

// FUNCTION: 0x004E9C60 ECBase::ECDynArray<ECResMan::ReadRequestTask *>::At
// FUNCTION: 0x004E9C90 ECResMan::ReadRequestTask::`scalar deleting destructor'
// FUNCTION: 0x004E9CB0 ChunkPool<ECResMan::ReadRequestTask>::Release
// FUNCTION: 0x004E9DD0 ChunkPool<ECResMan::ReadRequestTask>::ReleaseAll

// FUNCTION: 0x004E9E20
int ECResMan::ReadRequestTask::Execute(float param_1)
{
    ECMemory::PoolScope scope(this->poolId);
    if (this->statusTask == 0)
    {
        return 5;
    }
    ECFileAccess::FileAccess *f = this->file;
    this->statusTask->mutex.Lock(-1);
    ReadRequest *st = this->statusTask;
    int status = st->status;
    if (status != 4)
    {
        Resource *r;
        status = 5;
        r = st->resource;
        if (f == 0 && this->name.size() > 0)
        {
            f = new ECFileAccess::FileAccess(this->name, DAT_00AF0444, DAT_00AF0458, this->accessHint);
        }
        if (f != 0)
        {
            if (f->handle != INVALID_HANDLE_VALUE)
            {
                if (f->Seek(DAT_00AF0460, r->offset, 0) != 0xffffffff)
                {
                    unsigned int size = r->fileSize;
                    unsigned char *buf = static_cast<unsigned char *>(::operator new(size));
                    r->bytes = buf;
                    if (buf != 0)
                    {
                        if (f->Read(buf, size, 1) == size)
                            status = 3;
                    }
                }
            }
        }
    }
    if (f != 0 && this->file == 0)
        delete f;
    this->statusTask->status = status;
    this->statusTask->mutex.Unlock();
    if (status == 4)
    {
        delete statusTask;
    }
    if (this->waiter != 0 && status == 3)
    {
        Multithreading::ThreadManager::Get()->QueueTask(this->waiter, 0);
    }
    ReadRequestTask *self = this;
    s_taskPool.Release(&self);
    return status;
}

// FUNCTION: 0x004E9FD0 ChunkPool<ECResMan::ReadRequestTask>::~ChunkPool
// FUNCTION: 0x004EA080 ChunkPool<ECResMan::ReadRequestTask>::Grow
// FUNCTION: 0x004EA130 ChunkPool<ECResMan::ReadRequestTask>::Acquire
// FUNCTION: 0x004EA220 ChunkPool<ECResMan::ReadRequestTask>::ChunkPool
// FUNCTION: 0x004EA2B0 ChunkPool<ECResMan::ReadRequestTask>::AcquireAndInit

// FUNCTION: 0x004EA310
ECResMan::ReadRequestTask *ECResMan::ReadRequestTask::CreateForFile(ECFileAccess::FileAccess *file, int a, int b,
                                                                    Multithreading::Task *c)
{
    ReadRequestTask *self = s_taskPool.AcquireAndInit();
    if (self != 0)
    {
        self->Init(file, a, b, c, PoolIdTop(), GetMaxInt());
    }
    return self;
}

// FUNCTION: 0x004EA350
Multithreading::Task *__cdecl ECResMan::ReadRequestTask::CreateForPath(ECBase::ECString *path, int a, int b,
                                                                       Multithreading::Task *c)
{
    ReadRequestTask *task = s_taskPool.AcquireAndInit();
    if (task != 0)
    {
        task->InitWithPath(*path, a, b, c, PoolIdTop(), GetMaxInt());
    }
    return task;
}

// FUNCTION: 0x00ACEE30 `dynamic initializer for 'DAT_00c301f0''
// FUNCTION: 0x00ACEE40 `dynamic initializer for 'DAT_00c301e8''
