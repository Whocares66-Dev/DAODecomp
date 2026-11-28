#include "Multithreading/Task.h"
#include "Multithreading/TaskQueue.h"
#include "ECMemory/Pools.h"

namespace Stub
{
int __cdecl ReturnMaxInt();
}

// From src/Core/0x00401C70_Multithreading_Task_RunInline.cpp
// FUNCTION: 0x00401C70
int Multithreading::Task::RunInline()
{
    return Execute(1000.0f);
}

// From src/Core/0x004C4DA0_Multithreading_Task_Task.cpp
// FUNCTION: 0x004C4DA0
Multithreading::Task::Task(int kind)
{
    unk4 = 100;
    unk8 = 0;
    priority = kind;
    unk10[0] = ECMemory::GetCurrentPoolId();
    unk10[1] = Stub::ReturnMaxInt();
}

// FUNCTION: 0x004C4E20
Multithreading::Task *Multithreading::Task::RemoveFromQueue(void *owner)
{
    static_cast<TaskQueue *>(owner)->queues.PopFront();
    return this;
}

// FUNCTION: 0x00572A50 Multithreading::Task::~Task
