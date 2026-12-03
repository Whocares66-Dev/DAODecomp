// The original translation unit of the object 0x004C4E20..0x004C4E40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Multithreading/Task.h"
#include "Multithreading/TaskQueue.h"
#include "ECMemory/Pools.h"
#include "IntLimits.h"

// FUNCTION: 0x004C4E20
Multithreading::Task *Multithreading::Task::RemoveFromQueue(void *owner)
{
    static_cast<TaskQueue *>(owner)->queues.PopFront();
    return this;
}
