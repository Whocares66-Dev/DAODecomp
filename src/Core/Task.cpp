// The original translation unit of the object 0x004C4DA0..0x004C4E40, functions in exe order.

#include "PCH/CorePCH.h"
#include "Multithreading/Task.h"
#include "Multithreading/TaskQueue.h"
#include "ECMemory/Pools.h"
#include "ECResMan/ReadRequest.h"
#include "IntLimits.h"
class Resource;

// FUNCTION: 0x004C4DA0
Multithreading::Task::Task(int kind)
{
    queuePriority = 100;
    statusTask = 0;
    priority = kind;
    unk10[0] = ECMemory::GetCurrentPoolId();
    unk10[1] = GetMaxInt();
}

// FUNCTION: 0x004C4DE0
ECResMan::ReadRequest::ReadRequest(Resource *resource) : mutex(true, 9)
{
    this->resource = resource;
    this->status = 0;
}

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
