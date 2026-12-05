// The original translation unit of the object 0x004C4E10..0x004C4E40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Multithreading/Task.h"
#include "Multithreading/TaskQueue.h"

// FUNCTION: 0x004C4E10
unsigned int Multithreading::TaskKeyOf::operator()(const Task *task) const
{
    return task->queuePriority;
}

// FUNCTION: 0x004C4E20
Multithreading::Task *Multithreading::Task::RemoveFromQueue(void *owner)
{
    static_cast<TaskQueue *>(owner)->queues.PopFront();
    return this;
}
