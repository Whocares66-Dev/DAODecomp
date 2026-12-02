// The original translation unit of the object 0x004E9B20..0x004EA390 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Multithreading/ThreadManager.h"
#include "ECResMan/ReadRequestTask.h"
#include "ECResMan/TaskPool.h"
#include "ECResMan/ReadRequest.h"
#include "Resource.h"
#include "ECFileAccess/FileAccess.h"

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0458;

extern const unsigned char DAT_00AF0460;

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
__forceinline void ReleaseReadRequestTask(ReadRequestTask *task)
{
    ReadRequestTask *self = task;
    ReadRequestTask::s_taskPool.Release((unsigned int *)&self);
}

} // namespace ECResMan

#include "Multithreading/ScopedLock.h"

template <> ECBase::ECDynArray<void *>::ECDynArray(unsigned int);

template <> ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int);

template <> inline ECBase::ECDynArray<void *>::~ECDynArray()
{
}

template <> inline ECBase::ECDynArray<unsigned int>::~ECDynArray()
{
}

template <> unsigned int &ECBase::ECDynArray<unsigned int>::operator[](unsigned int);

template <> void std::vector<void *>::_Tidy() throw();

template <> void std::vector<unsigned int>::_Tidy() throw();

template <> std::vector<void *>::size_type std::vector<void *>::size() const;

template <> void std::vector<void *>::push_back(void *const &);

template <> void std::vector<unsigned int>::resize(size_type);

static __forceinline unsigned int *InlineAt(ECBase::ECDynArray<unsigned int> &arr, unsigned int n)
{
    if (n < arr.InlineSize())
    {
        return &arr.CheckedAt(n);
    }
    return &ECBase::ECDynArray<unsigned int>::s_default;
}

namespace ECResMan
{
struct Slot
{
    ReadRequestTask *volatile p;
};

struct TaskGuard
{
    ReadRequestTask *q;
    TaskGuard(ReadRequestTask *x)
    {
        *(ReadRequestTask *volatile *)&q = x;
    }
    ~TaskGuard()
    {
        q = 0;
    }
};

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

// From src/Resources/0x004E9CB0_ECResMan_TaskPool_Release.cpp
// FUNCTION: 0x004E9CB0
void ECResMan::TaskPool::Release(unsigned int *taskRef)
{
    Multithreading::ScopedLock lock(&mutex24, false);
    lock.Lock(-1);
    unsigned int idx = (unsigned int)taskSlots.IndexOf(*taskRef);
    if (idx == 0xffffffff)
    {
        return;
    }
    if (idx >= activeTaskCount)
    {
        return;
    }
    ((ReadRequestTask *)*taskRef)->~ReadRequestTask();
    activeTaskCount = activeTaskCount - 1;
    *InlineAt(taskSlots, idx) = *InlineAt(taskSlots, activeTaskCount);
    *InlineAt(taskSlots, activeTaskCount) = *taskRef;
    *taskRef = 0;
}

// From src/Resources/0x004E9DD0_ECResMan_TaskPool_ReleaseAll.cpp

namespace ECResMan
{
// FUNCTION: 0x004E9DD0
void TaskPool::ReleaseAll()
{
    unsigned int i = 0;
    if (activeTaskCount > 0)
    {
        do
        {
            unsigned int *ref;
            if (i < taskSlots.InlineSize())
            {
                ref = taskSlots.RawFirst() + i;
            }
            else
            {
                ref = &ECBase::ECDynArray<unsigned int>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < activeTaskCount);
    }
    activeTaskCount = 0;
}

} // namespace ECResMan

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

// From src/Resources/0x004E9FD0_ECResMan_TaskPool_TaskPool.cpp
// FUNCTION: 0x004E9FD0
ECResMan::TaskPool::~TaskPool()
{
    ReleaseAll();
    unsigned i = 0;
    if (allocationBlocks.size() > 0)
    {
        do
        {
            ::operator delete(allocationBlocks[i]);
            ++i;
        } while (i < allocationBlocks.size());
    }
}

// From src/Resources/0x004EA080_ECResMan_TaskPool_Grow.cpp
// FUNCTION: 0x004EA080
bool ECResMan::TaskPool::Grow(unsigned int count)
{
    unsigned int n = count;
    if (count <= 1)
    {
        n = 1;
    }
    unsigned char *block = (unsigned char *)::operator new(n * 0x48);
    if (block == 0)
    {
        return false;
    }
    reinterpret_cast<void *&>(count) = (void *)block;
    allocationBlocks.push_back(reinterpret_cast<void *&>(count));
    ECBase::ECDynArray<unsigned int> &list = taskSlots;
    unsigned int idx = list.InlineSize();
    list.resize(idx + n);
    if (n > 0)
    {
        count = idx * 4;
        do
        {
            unsigned int *slot;
            if (list.RawFirst() == 0 || idx >= list.InlineSize())
            {
                slot = &ECBase::ECDynArray<unsigned int>::s_default;
            }
            else
            {
                slot = list.RawFirst();
                _ReadWriteBarrier();
                (char *&)slot += count;
            }
            _ReadWriteBarrier();
            count += 4;
            *slot = (unsigned int)block;
            ++idx;
            block += 0x48;
            --n;
        } while (n != 0);
    }
    return true;
}

// From src/Resources/0x004EA130_ECResMan_TaskPool_Acquire.cpp
// FUNCTION: 0x004EA130
void *ECResMan::TaskPool::Acquire()
{
    void *result = 0;
    Multithreading::ScopedLock lock(&mutex24, false);
    if (lock.Lock(-1))
    {
        unsigned int count = taskSlots.InlineSize();
        unsigned int idx = activeTaskCount;
        if (idx < count)
        {
            activeTaskCount = idx + 1;
            result = (void *)*InlineAt(taskSlots, idx);
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = activeTaskCount;
                activeTaskCount = idx + 1;
                result = (void *)taskSlots[idx];
            }
        }
        lock.Unlock();
    }
    return result;
}

// From src/Resources/0x004EA220_ECResMan_TaskPool_TaskPool.cpp
// FUNCTION: 0x004EA220
ECResMan::TaskPool::TaskPool(unsigned int count)
    : allocationBlocks(0), taskSlots(0), activeTaskCount(0), mutex24(false, 0)
{
    if (count > 0)
    {
        Grow(count);
    }
}

namespace ECResMan
{
// FUNCTION: 0x004EA2B0
ReadRequestTask *TaskPool::NewReadRequestTask()
{
    ReadRequestTask *r = (ReadRequestTask *)Acquire();
    Slot s;
    s.p = r;
    if (r != 0)
    {
        TaskGuard g(r);
        r->ReadRequestTask::ReadRequestTask();
    }
    return r;
}

} // namespace ECResMan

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
