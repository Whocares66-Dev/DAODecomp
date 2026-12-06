// The original translation unit of the object 0x00572630..0x00572A60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/Task.h"
#include "Multithreading/TaskQueue.h"
#include "ECMemory/Pools.h"
#include "IntLimits.h"

// From src/Core/0x004C4DA0_Multithreading_Task_Task.cpp
// FUNCTION: 0x00572A50 Multithreading::Task::~Task
// FUNCTION: 0x004C4DA0
Multithreading::Task::Task(int kind)
{
    queuePriority = 100;
    statusTask = 0;
    priority = kind;
    unk10[0] = ECMemory::GetCurrentPoolId();
    unk10[1] = GetMaxInt();
}
