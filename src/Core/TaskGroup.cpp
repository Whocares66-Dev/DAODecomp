#include "PCH/CorePCH.h"
#include "Multithreading/TaskGroup.h"
#include <windows.h>
#undef Yield
#include "Multithreading/ThreadManager.h"
#include "Multithreading/TaskQueue.h"
#include "Multithreading/ThreadFunctions.h"

namespace Multithreading
{
}

extern "C" unsigned long __stdcall GetTickCount(); // called through the import thunk, not dllimport

extern Multithreading::ThreadManager *g_threadManager;

// FUNCTION: 0x004D7C40
void Multithreading::TaskGroup::RunNextTask()
{
    int idx = nextTaskIndex.PostDecrement();
    if (idx >= 0)
    {
        Task *&t = tasks[idx];
        t->Execute(1.0f);
        outstandingTaskCount.PostDecrement();
    }
    else
    {
        nextTaskIndex.Exchange(-1);
    }
}

// FUNCTION: 0x004D7CA0
void Multithreading::TaskGroup::RunInline()
{
    do
    {
        RunNextTask();
    } while (nextTaskIndex.Get() >= 0);
    removedFromQueue = true;
    queueRemovalAcknowledged = true;
}

// From src/Core/0x004D7CD0_Multithreading_TaskGroup_Wait.cpp
// FUNCTION: 0x004D7CD0
void Multithreading::TaskGroup::Wait()
{
    do
    {
        RunNextTask();
    } while (nextTaskIndex.Get() >= 0);
    if (this->queueRemovalAcknowledged == 0)
    {
        do
        {
            Multithreading::Yield();
        } while (this->queueRemovalAcknowledged == 0);
    }
    DWORD start = GetTickCount();
    int v = outstandingTaskCount.Get();
    while (v > 0 && GetTickCount() - start <= 0x3e8)
    {
        Multithreading::Yield();
        v = outstandingTaskCount.Get();
    }
}

// From src/Core/0x004D7D40_Multithreading_TaskGroup_Execute.cpp
// FUNCTION: 0x004D7D40
int Multithreading::TaskGroup::Execute(float dt)
{
    RunNextTask();
    if (this->removedFromQueue != 0)
    {
        this->queueRemovalAcknowledged = 1;
    }
    return 3;
}

// From src/Core/0x004D7D60_Multithreading_TaskGroup_Begin.cpp
// FUNCTION: 0x004D7D60
void Multithreading::TaskGroup::Begin()
{
    if (!ThreadManager::Get()->IsShuttingDown())
    {
        nextTaskIndex.Exchange(tasks.size() - 1);
        outstandingTaskCount.Exchange(tasks.size());
    }
}

// From src/Core/0x004D7DC0_Multithreading_TaskGroup_TaskGroup.cpp
// FUNCTION: 0x004D7DC0
Multithreading::TaskGroup::~TaskGroup()
{
    if (g_threadManager != 0)
        ThreadManager::Get()->RemoveTask(this);
}

// FUNCTION: 0x004D7E30
inline const wchar_t *Multithreading::TaskGroup::GetName()
{
    return L"TaskGroup";
}

// Folded with Renderer::FrameBufferEffect::GetStageCount (0x0045F4E0).
int Multithreading::TaskGroup::GetStageCount()
{
    Task **first = tasks.RawFirst();
    if (first == 0)
    {
        return 0;
    }
    return static_cast<int>(tasks.RawLast() - first);
}

// FUNCTION: 0x004D7E60
inline Multithreading::Task *Multithreading::TaskGroup::RemoveFromQueue(void *owner)
{
    TaskQueue *queue = static_cast<TaskQueue *>(owner);
    if (nextTaskIndex.Get() < 0)
    {
        if (queue->queues.Front() == this)
        {
            queue->queues.PopFront();
            removedFromQueue = true;
        }
    }
    return this;
}

// From src/Core/0x004D7EA0_Multithreading_TaskGroup_TaskGroup.cpp
// FUNCTION: 0x004D7EA0
Multithreading::TaskGroup::TaskGroup() : Task(0), tasks(0)
{
    nextTaskIndex.Exchange(-1);
    removedFromQueue = true;
    queueRemovalAcknowledged = true;
}
