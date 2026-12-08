// The original translation unit of the object 0x004BBD40..0x004BE890 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Multithreading/ThreadManager.h"
#include "Multithreading/Task.h"
#include "ECResMan/ReadRequest.h"
#include "Eclipse/DAThreadManager.h"
#include "Multithreading/Thread.h"
#include "Multithreading/TaskQueue.h"
#undef Yield
#include "Multithreading/TaskDeque.h"
#include <algorithm>

inline Multithreading::TaskQueueVector::TaskQueueVector(unsigned int count) : ECBase::ECDynArray<TaskQueue *>(count)
{
}

inline Multithreading::TaskQueueVector::~TaskQueueVector()
{
}

namespace Multithreading
{
void Yield();

} // namespace Multithreading
unsigned int g_renderThreadId;

Multithreading::ThreadManager *g_threadManager;

extern "C" char *__cdecl _strdup(const char *);

struct ThreadNameInfo
{
    unsigned int dwType;
    char *szName;
    unsigned int dwThreadID;
    unsigned int dwFlags;
};

void *__cdecl memset(void *, int, unsigned int);

inline Multithreading::TaskQueue *&Multithreading::TaskQueueVector::FirstOrDefault()
{
    if (size() > 0)
        return ElementAt(0);
    return ECBase::ECDynArray<TaskQueue *>::s_default;
}

// From src/Core/0x004BBD40_Multithreading_GetCurrentThreadId.cpp

namespace Multithreading
{
unsigned int GetCurrentThreadId();

} // namespace Multithreading
// FUNCTION: 0x004BBD40
unsigned int Multithreading::GetCurrentThreadId()
{
    return ::GetCurrentThreadId();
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
void Multithreading::ThreadManager::SetThreadName(unsigned int threadId, const char *name)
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
    // VC8 emits the filter funclet at 0x004BBDDB.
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

// FUNCTION: 0x004BC080
bool Multithreading::TaskPriorityMap::IsEmpty()
{
    const PriorityQueues &queues = *this;
    const_iterator it = queues.begin();
    while (true)
    {
        if (it != end())
        {
            if (it->second.empty())
                ++it;
            else
                return false;
        }
        else
        {
            return true;
        }
    }
}

template __declspec(noinline) std::deque<Multithreading::Task *>::reference std::deque<Multithreading::Task *>::front();

// FUNCTION: 0x004BC0F0
Multithreading::Task *&Multithreading::TaskPriorityMap::Front()
{
    for (iterator it = begin(); it != end(); ++it)
    {
        if (!it->second.empty())
            return it->second.front();
    }
    return s_nullTask;
}

// FUNCTION: 0x004BC1E0
Multithreading::Task *Multithreading::TaskDeque::PopFront()
{
    if (empty())
    {
        return s_nullTask;
    }
    Task *&task = front();
    pop_front();
    return task;
}

// From src/Core/0x004BC2F0_Multithreading_ThreadManager_StartAndWait.cpp
// FUNCTION: 0x004BC2F0
void Multithreading::ThreadManager::StartAndWait()
{
    for (Thread **cur = threads.Begin(); cur != threads.End(); ++cur)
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
    for (TaskQueue **cur = workerQueues.Begin(); cur != workerQueues.End(); ++cur)
    {
        (*cur)->sem.Release(1);
    }
}

// FUNCTION: 0x004BC450
Multithreading::Task *Multithreading::ThreadManager::GetNextTask(unsigned int threadIndex)
{
    TaskQueue *queue = *workerQueues.GetOrDefault(threadIndex);
    queue->mutex.Lock(-1);
    if (queue->queues.IsEmpty() && !IsShuttingDown())
    {
        queue->mutex.Unlock();
        queue->sem.Wait(-1);
        queue->mutex.Lock(-1);
    }
    Task *task = queue->queues.Front();
    if (task)
        task = task->RemoveFromQueue(queue);
    queue->mutex.Unlock();
    return task;
}

// FUNCTION: 0x004BC4E0 ECBase::ECDynArray<?>::Back

// FUNCTION: 0x004BC540
Multithreading::Task *Multithreading::TaskPriorityMap::PopFront()
{
    for (iterator it = begin(); it != end(); ++it)
    {
        if (!it->second.empty())
            return it->second.PopFront();
    }
    return s_nullTask;
}

// From src/Core/0x004BC6A0_Multithreading_ThreadManager_ClearAllQueues.cpp
// FUNCTION: 0x004BC6A0
bool Multithreading::ThreadManager::ClearAllQueues()
{
    for (TaskQueue **it = taskQueues.Begin(); it != taskQueues.End(); ++it)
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

// FUNCTION: 0x004BC9D0
bool Multithreading::TaskDeque::Remove(Task *&task)
{
    iterator it = std::find(begin(), end(), task);
    if (it != end())
    {
        erase(it);
        return true;
    }
    return false;
}

Multithreading::Task *Multithreading::TaskDeque::s_nullTask;

// From src/Core/0x004BCC80_Multithreading_TaskPriorityMap_Remove.cpp
// FUNCTION: 0x004BCC80
bool Multithreading::TaskPriorityMap::Remove(Task *&task)
{
    TaskKeyOf keyOf = {};
    unsigned int key = keyOf(task);
    const_iterator it = find(key);
    if (it != end())
    {
        return const_cast<TaskDeque &>(it->second).Remove(task);
    }
    return false;
}

// FUNCTION: 0x004BCD10 std::deque<Multithreading::Task *>::push_back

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

// FUNCTION: 0x004BDCF0
Multithreading::TaskQueue::~TaskQueue()
{
}

// FUNCTION: 0x004BDE40
Multithreading::TaskQueue::TaskQueue() : mutex(true, 8), sem(0, 0x7fffffff)
{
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
        workerQueues.push_back(taskQueues.Back());
        queueByKind[kind] = taskQueues.Back();
        return (void *)kind;
    }
    workerQueues.push_back(taskQueues.FirstOrDefault());
    TaskQueue *&queue = taskQueues.FirstOrDefault();
    queueByKind[kind] = queue;
    return &queue;
}

// FUNCTION: 0x004BE350
void Multithreading::TaskQueueVector::DeleteAll(bool erase)
{
    unsigned int count = (unsigned int)size();
    for (unsigned int i = 0; i < count; ++i)
    {
        TaskQueue *slot = ElementAt(i);
        delete slot;
    }
    if (erase)
    {
        clear();
        std::vector<TaskQueue *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}

Multithreading::Task *Multithreading::TaskPriorityMap::s_nullTask;

// FUNCTION: 0x004BE470 std::map<unsigned int,Multithreading::TaskDeque>::operator[]

// The executable calls the vectors' teardown out of line.
// From src/Core/0x004BE560_Multithreading_ThreadManager_ThreadManager.cpp
// FUNCTION: 0x004BE560
Multithreading::ThreadManager::~ThreadManager()
{
    threads.DeleteAllVirtual(0);
    taskQueues.DeleteAll(false);
}

// From src/Core/0x004BE610_Multithreading_ThreadManager_QueueTask.cpp
// FUNCTION: 0x004BE610
bool Multithreading::ThreadManager::QueueTask(Task *waiter, ECResMan::ReadRequest *status)
{
    if (status != 0)
    {
        status->status = 1;
    }
    Task *arg = waiter;
    arg->statusTask = status;
    TaskQueue *slot = queueByKind[arg->index];
    if (slot == 0)
    {
        arg->RunInline();
        return true;
    }
    slot->mutex.Lock(-1);
    TaskKeyOf keyExtractor;
    memset(&keyExtractor, 0, sizeof(keyExtractor));
    unsigned int key = keyExtractor(arg);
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
    unsigned count = taskQueues.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        TaskQueue *slot = taskQueues[i];
        if (slot != saved && slot)
        {
            slot->mutex.Lock(-1);
            while (!slot->queues.IsEmpty())
            {
                Task *task = slot->queues.Front();
                slot->queues.PopFront();
                QueueTask(task, task->statusTask);
            }
            slot->mutex.Unlock();
        }
    }
    for (Thread **it = threads.Begin(); it != threads.End(); ++it)
    {
        if ((!shuttingDown && !(*it)->isFirstThread) || shuttingDown)
            (*it)->WaitForExit();
    }
    while (!shuttingDown)
    {
        Thread *thread = threads[0];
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
    threads.DeleteAllVirtual(0);
    return result;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Multithreading::ThreadManager::IsMultithreaded()
{
    return 0;
}

// FUNCTION: 0x007B7440 ECBase::ECDynArray<Multithreading::Thread *>::DeleteAllVirtual
