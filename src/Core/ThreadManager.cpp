#include "Multithreading/ThreadManager.h"
#include "Multithreading/Task.h"
#include "Eclipse/DAThreadManager.h"
#include "Multithreading/Thread.h"
#include "Multithreading/TaskQueue.h"
#undef Yield

// These VC8 instantiations are called out of line by the executable.
template <> std::vector<Multithreading::Thread *>::vector(unsigned int);
template <> void std::vector<Multithreading::Thread *>::_Tidy() throw();
template <> __declspec(noalias) void std::vector<Multithreading::Thread *>::push_back(Multithreading::Thread *const &);

template <> std::vector<Multithreading::TaskQueue *>::vector(unsigned int);
template <> void std::vector<Multithreading::TaskQueue *>::_Tidy() throw();
template <>
__declspec(noalias) void std::vector<Multithreading::TaskQueue *>::push_back(Multithreading::TaskQueue *const &);

inline Multithreading::TaskQueueVector::TaskQueueVector(unsigned int count) : std::vector<TaskQueue *>(count)
{
}
__forceinline Multithreading::TaskQueueVector::~TaskQueueVector()
{
}

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    T *Back();
    void DeleteAllVirtual(unsigned char);
    static T s_default;
};
} // namespace ECBase
namespace Multithreading
{
void Yield();
}
template <> void std::deque<Multithreading::Task *>::push_back(Multithreading::Task *const &);
template <>
Multithreading::PriorityQueues::mapped_type &Multithreading::PriorityQueues::operator[](const unsigned int &);

extern Multithreading::ThreadManager *g_threadManager;
extern "C" char *__cdecl _strdup(const char *);
struct ThreadNameInfo
{
    unsigned int dwType;
    char *szName;
    unsigned int dwThreadID;
    unsigned int dwFlags;
};
void *__cdecl memset(void *, int, unsigned int);
extern Multithreading::TaskQueue *DAT_00C2B594;

inline Multithreading::TaskQueue *&Multithreading::TaskQueueVector::FirstOrDefault()
{
    if (size() > 0)
        return (*this)[0];
    return DAT_00C2B594;
}
namespace Multithreading
{
template <class T> class ThreadArrayView
{
  public:
    int unk0;
    T *first;
    T *last;
    T *limit;
    class iterator
    {
      public:
        ThreadArrayView *cont;
        T *ptr;
        __forceinline iterator(T *p, ThreadArrayView *v)
        {
            if (!(v == 0 || (v->first <= p && p <= v->last)))
                _invalid_parameter_noinfo();
            cont = v;
            ptr = p;
        }
        __forceinline T &operator*() const
        {
            if (cont == 0)
                _invalid_parameter_noinfo();
            if (!(ptr < cont->last))
                _invalid_parameter_noinfo();
            return *ptr;
        }
        __forceinline iterator &operator+=(int off)
        {
            if (cont == 0)
                _invalid_parameter_noinfo();
            if (!(ptr + off <= cont->last && ptr + off >= cont->first))
                _invalid_parameter_noinfo();
            ptr += off;
            return *this;
        }
        __forceinline iterator operator-(int off) const
        {
            iterator tmp = *this;
            return tmp += -off;
        }
    };
    unsigned size() const
    {
        return first == 0 ? 0 : last - first;
    }
    bool empty() const
    {
        return size() == 0;
    }
    iterator begin()
    {
        return iterator(first, this);
    }
    iterator end()
    {
        return iterator(last, this);
    }
    T &front()
    {
        return *begin();
    }
    T &back()
    {
        return *(end() - 1);
    }
    T *Begin()
    {
        return !empty() ? &front() : 0;
    }
    T *End()
    {
        return !empty() ? &back() + 1 : 0;
    }
};
class QueueArrayView
{
  public:
    int alval;
    TaskQueue **first;
    TaskQueue **last;
    TaskQueue **endp;

    class iterator
    {
      public:
        QueueArrayView *cont;
        TaskQueue **ptr;
        iterator(TaskQueue **p, QueueArrayView *v)
        {
            if (!(v == 0 || (v->first <= p && p <= v->last)))
                _invalid_parameter_noinfo();
            cont = v;
            ptr = p;
        }
        TaskQueue *&operator*() const
        {
            if (cont == 0)
                _invalid_parameter_noinfo();
            if (!(ptr < cont->last))
                _invalid_parameter_noinfo();
            return *ptr;
        }
        iterator &operator+=(int off)
        {
            if (cont == 0)
                _invalid_parameter_noinfo();
            if (!(ptr + off <= cont->last && ptr + off >= cont->first))
                _invalid_parameter_noinfo();
            ptr += off;
            return *this;
        }
        iterator operator-(int off) const
        {
            iterator tmp = *this;
            return tmp += -off;
        }
    };

    unsigned size() const
    {
        return first == 0 ? 0 : last - first;
    }
    bool empty() const
    {
        return size() == 0;
    }
    iterator begin()
    {
        return iterator(first, this);
    }
    iterator end()
    {
        return iterator(last, this);
    }
    TaskQueue *&front()
    {
        return *begin();
    }
    TaskQueue *&back()
    {
        return *(end() - 1);
    }

    TaskQueue **Begin()
    {
        return !empty() ? &front() : 0;
    }
    TaskQueue **End()
    {
        return !empty() ? &back() + 1 : 0;
    }
};
template <class T> class DrainArrayView
{
  public:
    int unk0;
    T *first;
    T *last;
    int unkC;
    static T s_default;
    unsigned size() const
    {
        if (first == 0)
            return 0;
        return last - first;
    }
    T &operator[](unsigned i)
    {
        if (i < size())
        {
            if (i >= size())
                _invalid_parameter_noinfo();
            return first[i];
        }
        return ECBase::ECDynArray<T>::s_default;
    }
    class iterator
    {
      public:
        DrainArrayView *cont;
        T *ptr;
        iterator(T *p, DrainArrayView *v)
        {
            if (!(v != 0 && v->first <= p && p <= v->last))
                _invalid_parameter_noinfo();
            cont = v;
            ptr = p;
        }
        T &operator*() const
        {
            if (cont == 0)
                _invalid_parameter_noinfo();
            if (!(ptr < cont->last))
                _invalid_parameter_noinfo();
            return *ptr;
        }
        iterator &operator+=(int off)
        {
            if (cont == 0)
                _invalid_parameter_noinfo();
            if (!(ptr + off <= cont->last && ptr + off >= cont->first))
                _invalid_parameter_noinfo();
            ptr += off;
            return *this;
        }
        iterator operator-(int off) const
        {
            iterator tmp = *this;
            return tmp += -off;
        }
    };
    T &front()
    {
        return *iterator(first, this);
    }
    T &back()
    {
        return *(iterator(last, this) - 1);
    }
    T *begin()
    {
        return size() ? &front() : 0;
    }
    T *end()
    {
        return size() ? &back() + 1 : 0;
    }
};
} // namespace Multithreading
class Stub
{
  public:
    unsigned char flag;
    unsigned int GetDword_0x4_OfArg(const void *);
};
// From src/Core/0x004010C0_Multithreading_ThreadManager_Create.cpp
// FUNCTION: 0x004010C0
void Multithreading::ThreadManager::Create()
{
    Eclipse::DAThreadManager *local = new Eclipse::DAThreadManager();
    g_threadManager = local;
}

// From src/Core/0x004BBD50_Multithreading_ThreadManager_ResetEvent.cpp
// FUNCTION: 0x004BBD50
bool Multithreading::ThreadManager::ResetEvent()
{
    return event.Reset();
}

// From src/Core/0x004BBD60_Multithreading_ThreadManager_WaitEvent.cpp
// FUNCTION: 0x004BBD60
bool Multithreading::ThreadManager::WaitEvent()
{
    return event.Wait(0xffffffff);
}

// From src/Core/0x004BBD70_Multithreading_ThreadManager_SetThreadName.cpp
// FUNCTION: 0x004BBD70
void __stdcall Multithreading::ThreadManager::SetThreadName(unsigned int threadId, const char *name)
{
    ThreadNameInfo info;
    info.dwType = 0x1000;
    info.szName = _strdup(name);
    info.dwThreadID = threadId;
    info.dwFlags = 0;
    __try
    {
        RaiseException(0x406d1388, 0, 4, (ULONG_PTR *)&info);
    }
    __except (EXCEPTION_CONTINUE_EXECUTION)
    {
    }
}

// From src/Core/0x004BBE00_Multithreading_ThreadManager_Get.cpp
// FUNCTION: 0x004BBE00
Multithreading::ThreadManager *Multithreading::ThreadManager::Get()
{
    return g_threadManager;
}

// From src/Core/0x004BBE10_Multithreading_ThreadManager_Destroy.cpp
// FUNCTION: 0x004BBE10
void __cdecl Multithreading::ThreadManager::Destroy(void)
{
    if (g_threadManager != 0)
    {
        delete g_threadManager;
        g_threadManager = 0;
    }
}

// From src/Core/0x004BBE30_Multithreading_ThreadManager_IsShuttingDown.cpp
// FUNCTION: 0x004BBE30
bool Multithreading::ThreadManager::IsShuttingDown()
{
    return event.Wait(0);
}

// From src/Core/0x004BC2F0_Multithreading_ThreadManager_StartAndWait.cpp
// FUNCTION: 0x004BC2F0
void Multithreading::ThreadManager::StartAndWait()
{
    for (Thread **cur = ((ThreadArrayView<Thread *> *)&threads)->Begin();
         cur != ((ThreadArrayView<Thread *> *)&threads)->End(); ++cur)
    {
        (*cur)->Resume();
    }
    started = true;
    event.Wait(0xffffffff);
}

// From src/Core/0x004BC3A0_Multithreading_ThreadManager_RequestShutdown.cpp
// FUNCTION: 0x004BC3A0
void Multithreading::ThreadManager::RequestShutdown()
{
    event.Set();
    ThreadArrayView<TaskQueue *> *queues = (ThreadArrayView<TaskQueue *> *)&workerQueues;
    for (TaskQueue **cur = queues->Begin(); cur != queues->End(); ++cur)
    {
        (*cur)->sem.Release(1);
    }
}

// From src/Core/0x004BC6A0_Multithreading_ThreadManager_ClearAllQueues.cpp
// FUNCTION: 0x004BC6A0
bool Multithreading::ThreadManager::ClearAllQueues()
{
    for (TaskQueue **it = ((QueueArrayView *)&taskQueues)->Begin(); it != ((QueueArrayView *)&taskQueues)->End(); ++it)
    {
        TaskQueue *s = *it;
        s->mutex.Lock(-1);
        while (!s->queues.IsEmpty())
        {
            s->queues.PopFront();
        }
        s->mutex.Unlock();
    }
    return true;
}

// From src/Core/0x004BD4B0_Multithreading_ThreadManager_RemoveTask.cpp
// FUNCTION: 0x004BD4B0
bool Multithreading::ThreadManager::RemoveTask(Task *task)
{
    TaskQueue *m = queueByKind[task->priority];
    if (m == 0)
    {
        return false;
    }
    m->mutex.Lock(-1);
    bool removed = m->queues.Remove(task);
    if (removed)
    {
        m->sem.Wait(0);
    }
    m->mutex.Unlock();
    return removed;
}

// From src/Core/0x004BE090_Multithreading_ThreadManager_ThreadManager.cpp
// FUNCTION: 0x004BE090
Multithreading::ThreadManager::ThreadManager() : threads(0), taskQueues(0), workerQueues(0), event(0, 1)
{
    shuttingDown = false;
    started = false;
    TaskQueue *queue = new TaskQueue();
    taskQueues.push_back(queue);
    memset(queueByKind, 0, sizeof(queueByKind));
    queueByKind[0] = taskQueues.FirstOrDefault();
}

// From src/Core/0x004BE1A0_Multithreading_ThreadManager_CreateThread.cpp
// FUNCTION: 0x004BE1A0
void *Multithreading::ThreadManager::CreateThread(const wchar_t *name, int pooled, int kind, bool unknown)
{
    bool firstThread = threads.empty();
    Thread *thread = new Thread(threads.size(), name, firstThread, unknown, true);
    threads.push_back(thread);
    if (!pooled)
    {
        TaskQueue *queue = new TaskQueue();
        taskQueues.push_back(queue);
        ECBase::ECDynArray<TaskQueue *> *queues = (ECBase::ECDynArray<TaskQueue *> *)&taskQueues;
        workerQueues.push_back(*queues->Back());
        queueByKind[kind] = *queues->Back();
        return (void *)kind;
    }
    workerQueues.push_back(taskQueues.FirstOrDefault());
    TaskQueue *&queue = taskQueues.FirstOrDefault();
    queueByKind[kind] = queue;
    return &queue;
}

// The executable calls the vectors' teardown out of line.
// From src/Core/0x004BE560_Multithreading_ThreadManager_ThreadManager.cpp
// FUNCTION: 0x004BE560
Multithreading::ThreadManager::~ThreadManager()
{
    ((ECBase::ECDynArray<Thread *> *)&threads)->DeleteAllVirtual(0);
    taskQueues.DeleteAll(false);
}

// From src/Core/0x004BE610_Multithreading_ThreadManager_QueueTask.cpp
// FUNCTION: 0x004BE610
bool Multithreading::ThreadManager::QueueTask(Task *waiter, Task *task)
{
    if (task != 0)
    {
        task->unk4 = 1;
    }
    Task *arg = waiter;
    arg->unk8 = task;
    TaskQueue *slot = queueByKind[arg->index];
    if (slot == 0)
    {
        arg->RunInline();
        return true;
    }
    slot->mutex.Lock(-1);
    Stub s;
    s.flag = 0;
    unsigned int key = s.GetDword_0x4_OfArg(arg);
    std::deque<Task *> *q = &slot->queues[key];
    q->push_back(waiter);
    slot->mutex.Unlock();
    int count = arg->GetStageCount();
    slot->sem.Release(count);
    return true;
}

// From src/Core/0x004BE6A0_Multithreading_ThreadManager_DrainWorkerQueues.cpp
// FUNCTION: 0x004BE6A0
bool Multithreading::ThreadManager::DrainWorkerQueues()
{
    TaskQueue *saved = queueByKind[1];
    for (unsigned i = 0; i < 11; ++i)
        if (i != 1)
            queueByKind[i] = 0;
    unsigned count = ((DrainArrayView<TaskQueue *> *)&taskQueues)->size();
    for (unsigned i = 0; i < count; ++i)
    {
        TaskQueue *slot = (*(DrainArrayView<TaskQueue *> *)&taskQueues)[i];
        if (slot != saved && slot)
        {
            slot->mutex.Lock(-1);
            while (!slot->queues.IsEmpty())
            {
                Task *task = slot->queues.Front();
                slot->queues.PopFront();
                QueueTask(task, task->unk8);
            }
            slot->mutex.Unlock();
        }
    }
    for (Thread **it = ((DrainArrayView<Thread *> *)&threads)->begin();
         it != ((DrainArrayView<Thread *> *)&threads)->end(); ++it)
    {
        if ((!shuttingDown && !(*it)->isFirstThread) || shuttingDown)
            (*it)->WaitForExit();
    }
    while (!shuttingDown)
    {
        Thread *thread = (*(DrainArrayView<Thread *> *)&threads)[0];
        if (thread->isFirstThread && thread->waitingForFinalTask)
            break;
        Yield();
    }
    return true;
}

// From src/Core/0x004BE860_Multithreading_ThreadManager_StopWorkerThreads.cpp
// FUNCTION: 0x004BE860
bool Multithreading::ThreadManager::StopWorkerThreads()
{
    bool result = true;
    shuttingDown = true;
    if (!DrainWorkerQueues() || !ClearAllQueues())
    {
        result = false;
    }
    ((ECBase::ECDynArray<Thread *> *)&threads)->DeleteAllVirtual(0);
    return result;
}
