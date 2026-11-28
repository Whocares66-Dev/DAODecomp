#include "Multithreading/ThreadManager.h"
#include "ECResMan/ReadRequestTask.h"
#include "ECResMan/ReadRequest.h"
#include "Resource.h"
#include "ECFileAccess/FileAccess.h"

extern int DAT_00AF0444;
extern int DAT_00AF0458;
extern unsigned char DAT_00AF0460;

namespace ECMemory
{
void __cdecl PushPoolId(unsigned int id);
void __cdecl PopPoolId(unsigned int id) throw();
unsigned int __cdecl GetCurrentPoolId();

class PoolGuard
{
  public:
    unsigned int id;
    PoolGuard(const unsigned int &n) : id(n)
    {
        PushPoolId(id);
    }
    ~PoolGuard() throw()
    {
        PopPoolId(id);
    }
};
} // namespace ECMemory

namespace Stub
{
int __cdecl ReturnMaxInt();
}

namespace ECResMan
{
class TaskPool
{
  public:
    void Release(void *taskRef);
    ReadRequestTask *NewReadRequestTask();
};

__forceinline void ReleaseReadRequestTask(ReadRequestTask *task)
{
    ReadRequestTask *self = task;
    ReadRequestTask::s_taskPool.Release(&self);
}
} // namespace ECResMan

// From src/Resources/0x004E9B20_ECResMan_ReadRequestTask_ReadRequestTask.cpp
// FUNCTION: 0x004E9B20
ECResMan::ReadRequestTask::ReadRequestTask() : Multithreading::Task(3)
{
    file = 0;
    waiter = 0;
    poolId = 0;
    unk40 = 0;
    accessHint = 2;
}

// From src/Resources/0x004E9B90_ECResMan_ReadRequestTask_ReadRequestTask.cpp
// FUNCTION: 0x004E9B90
ECResMan::ReadRequestTask::~ReadRequestTask()
{
}

// From src/Resources/0x004E9BF0_ECResMan_ReadRequestTask_Init.cpp
// FUNCTION: 0x004E9BF0
void ECResMan::ReadRequestTask::Init(void *file, int a1, int a2, int a3, unsigned int a4, unsigned int a5)
{
    this->file = static_cast<ECFileAccess::FileAccess *>(file);
    waiter = reinterpret_cast<Multithreading::Task *>(a3);
    poolId = a4;
    unk40 = a5;
    accessHint = a2;
    unk4 = a1;
}

// From src/Resources/0x004E9C20_ECResMan_ReadRequestTask_InitWithPath.cpp
// FUNCTION: 0x004E9C20
void ECResMan::ReadRequestTask::InitWithPath(const ECBase::ECString &path, int a1, int a2, int a3, unsigned int a4,
                                             unsigned int a5)
{
    file = 0;
    name = path;
    waiter = reinterpret_cast<Multithreading::Task *>(a3);
    poolId = a4;
    unk40 = a5;
    accessHint = a2;
    unk4 = a1;
}

// From src/Resources/0x004E9E20_ECResMan_ReadRequestTask_Execute.cpp
// FUNCTION: 0x004E9E20
int ECResMan::ReadRequestTask::Execute(float param_1)
{
    ECMemory::PoolGuard guard(this->poolId);
    if (this->unk8 == 0)
    {
        return 5;
    }
    ECFileAccess::FileAccess *f = this->file;
    ((ReadRequest *)this->unk8)->mutex.Lock(-1);
    ReadRequest *st = (ReadRequest *)this->unk8;
    int status = st->unk4;
    if (status != 4)
    {
        Resource *r;
        status = 5;
        r = (Resource *)st->resource;
        if (f == 0 && this->name.size() > 0)
        {
            f = new ECFileAccess::FileAccess(this->name, DAT_00AF0444, DAT_00AF0458, this->accessHint);
        }
        if (f != 0)
        {
            if (f->handle != INVALID_HANDLE_VALUE)
            {
                if (f->Seek((unsigned char)DAT_00AF0460, r->offset, 0) != 0xffffffff)
                {
                    unsigned int size = r->fileSize;
                    void *buf = ::operator new(size);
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
    ((ReadRequest *)this->unk8)->unk4 = status;
    ((ReadRequest *)this->unk8)->mutex.Unlock();
    if (status == 4)
    {
        ReadRequest *s = (ReadRequest *)this->unk8;
        if (s != 0)
        {
            s->mutex.~Mutex();
            ::operator delete(s);
        }
    }
    if (this->waiter != 0 && status == 3)
    {
        Multithreading::ThreadManager::Get()->QueueTask(this->waiter, 0);
    }
    ReleaseReadRequestTask(this);
    return status;
}

// From src/Resources/0x004EA310_ECResMan_ReadRequestTask_CreateForFile.cpp
// FUNCTION: 0x004EA310
void *ECResMan::ReadRequestTask::CreateForFile(void *file, int a, int b, int c)
{
    ReadRequestTask *self = (ReadRequestTask *)s_taskPool.NewReadRequestTask();
    if (self != 0)
    {
        self->Init(file, a, b, c, ECMemory::GetCurrentPoolId(), Stub::ReturnMaxInt());
    }
    return self;
}

// From src/Resources/0x004EA350_ECResMan_ReadRequestTask_CreateForPath.cpp
// FUNCTION: 0x004EA350
void *__cdecl ECResMan::ReadRequestTask::CreateForPath(void *path, int a, int b, int c)
{
    ReadRequestTask *task = s_taskPool.NewReadRequestTask();
    if (task != 0)
    {
        task->InitWithPath(*(const ECBase::ECString *)path, a, b, c, ECMemory::GetCurrentPoolId(),
                           Stub::ReturnMaxInt());
    }
    return task;
}
