// Early Task/LocString/IObservable COMDAT cluster (0x00401C70..0x00401CB0).

#include "PCH/CorePCH.h"

#define LOCSTRING_COPY_CTOR
#define LOCSTRING_DTOR
#define LOCSTRING_ASSIGN
#include "Multithreading/Task.h"
#include "Multithreading/TaskQueue.h"
#include "ECMemory/Pools.h"
#include "IntLimits.h"
#include "LocString.h"
#include "Messages/IObservable.h"
// Emit Scaleform GAcquireInterface/GDefaultAcquireInterface/GMutex/GEvent/GSemaphore/GThread
// COMDATs (0x00401CD0..0x00401D70) in this Bucket B /EHsc unit (83B vector deleting dtor).
#include "gfx/GThreads.h"

// FUNCTION: 0x00401CE0 GAcquireInterface::`vector deleting destructor'

// FUNCTION: 0x00401D50 GEvent::`default constructor closure'

// FUNCTION: 0x00401D70 GThread::`default constructor closure'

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
void DestroyObservable(Messages::IObservable *object)
{
    object->Messages::IObservable::~IObservable();
}
} // namespace
#pragma inline_depth()
