// The original translation unit of the object 0x00401C70..0x004C4E40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define LOCSTRING_COPY_CTOR
#define LOCSTRING_DTOR
#define LOCSTRING_ASSIGN
#include "Multithreading/Task.h"
#include "Multithreading/TaskQueue.h"
#include "ECMemory/Pools.h"
#include "IntLimits.h"
#include "LocString.h"
#include "Messages/IObservable.h"

// From src/Core/0x00401C70_Multithreading_Task_RunInline.cpp
// FUNCTION: 0x00401C70
void Multithreading::Task::RunInline()
{
    Execute(1000.0f);
}

// FUNCTION: 0x00401C90
inline __declspec(noinline) LocString::~LocString()
{
}

void dao_emit_LocString_dtor(LocString *p)
{
    p->~LocString();
}

// Emit the same inline destructor as an out-of-line function in its owning
// unit.
#pragma inline_depth(0)
// FUNCTION: 0x00401CA0 Messages::IObservable::~IObservable
namespace
{
template <class T> void DestroyInPlace(T *object)
{
    object->T::~T();
}
template void DestroyInPlace(Messages::IObservable *);
} // namespace
#pragma inline_depth()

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
