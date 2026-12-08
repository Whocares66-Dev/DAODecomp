#pragma once

#include "ECBase/ECDynArray.h"
#include "Multithreading/Event.h"

namespace ECResMan
{
class ReadRequest;
}
namespace Multithreading
{
class Task;
class Thread;
class TaskQueue;

class TaskQueueVector : public ECBase::ECDynArray<TaskQueue *>
{
  public:
    explicit TaskQueueVector(unsigned int count);
    ~TaskQueueVector();
    void DeleteAll(bool);
    TaskQueue *&FirstOrDefault();
};

class ThreadManager
{
  public:
    ThreadManager();
    virtual ~ThreadManager();
    virtual Task *GetNextTask(unsigned int threadIndex);
    virtual void Initialize(bool singleThreaded) = 0;
    virtual bool IsMultithreaded();

    static ThreadManager *Create(); // 0x004010C0: returns the new manager (WinMain tests eax)
    static ThreadManager *Get();
    static void Destroy();
    void SetThreadName(unsigned int id, const char *name);
    bool ResetEvent();
    bool WaitEvent();
    bool IsShuttingDown();
    void StartAndWait();
    void RequestShutdown();
    bool ClearAllQueues();
    bool RemoveTask(Task *task);
    void *CreateThread(const wchar_t *name, int pooled, int kind, bool unknown);
    bool QueueTask(Task *waiter, ECResMan::ReadRequest *status);
    bool DrainWorkerQueues();
    bool StopWorkerThreads();

  protected:
    ECBase::ECDynArray<Thread *> threads;         // +0x04
    TaskQueueVector taskQueues;                   // +0x14
    TaskQueue *queueByKind[11];                   // +0x24
    ECBase::ECDynArray<TaskQueue *> workerQueues; // +0x50
    Event event;                                  // +0x60
    bool shuttingDown;                            // +0x64
    bool started;                                 // +0x65
};
} // namespace Multithreading
