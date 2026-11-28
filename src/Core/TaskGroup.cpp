#include "Multithreading/TaskGroup.h"
#include <windows.h>
#undef Yield
#include "Multithreading/ThreadManager.h"
#include "Multithreading/TaskQueue.h"

namespace Multithreading
{
void Yield();
}

DWORD FUN_0041E870();

extern Multithreading::ThreadManager *g_threadManager;

#pragma warning(push)
#pragma warning(disable : 4716)
// FUNCTION: 0x004D7CA0
int Multithreading::TaskGroup::RunInline()
{
    do
    {
        RunNextTask();
    } while (unk1C.Get() >= 0);
    unk19 = true;
    unk18 = true;
}
#pragma warning(pop)

// From src/Core/0x004D7CD0_Multithreading_TaskGroup_Wait.cpp
// FUNCTION: 0x004D7CD0
void Multithreading::TaskGroup::Wait()
{
    do
    {
        RunNextTask();
    } while (unk1C.Get() >= 0);
    if (this->unk18 == 0)
    {
        do
        {
            Multithreading::Yield();
        } while (this->unk18 == 0);
    }
    DWORD start = FUN_0041E870();
    int v = unk20.Get();
    while (v > 0 && FUN_0041E870() - start <= 0x3e8)
    {
        Multithreading::Yield();
        v = unk20.Get();
    }
}

// From src/Core/0x004D7D40_Multithreading_TaskGroup_Execute.cpp
// FUNCTION: 0x004D7D40
int Multithreading::TaskGroup::Execute(float dt)
{
    RunNextTask();
    if (this->unk19 != 0)
    {
        this->unk18 = 1;
    }
    return 3;
}

// From src/Core/0x004D7D60_Multithreading_TaskGroup_Begin.cpp
// FUNCTION: 0x004D7D60
void Multithreading::TaskGroup::Begin()
{
    if (!ThreadManager::Get()->IsShuttingDown())
    {
        unk1C.Exchange(tasks.size() - 1);
        unk20.Exchange(tasks.size());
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
const wchar_t *Multithreading::TaskGroup::GetName()
{
    return L"TaskGroup";
}

// FUNCTION: 0x004D7E60
Multithreading::Task *Multithreading::TaskGroup::RemoveFromQueue(void *owner)
{
    TaskQueue *queue = static_cast<TaskQueue *>(owner);
    if (unk1C.Get() < 0)
    {
        if (queue->queues.Front() == this)
        {
            queue->queues.PopFront();
            unk19 = true;
        }
    }
    return this;
}

// From src/Core/0x004D7EA0_Multithreading_TaskGroup_TaskGroup.cpp
// FUNCTION: 0x004D7EA0
Multithreading::TaskGroup::TaskGroup() : Task(0), tasks(0)
{
    unk1C.Exchange(-1);
    unk19 = true;
    unk18 = true;
}
