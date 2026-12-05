// The original translation unit of the object 0x004C4D00..0x004C4DE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/Task.h"
#include "Multithreading/TaskQueue.h"
#include "ECMemory/Pools.h"
#include "IntLimits.h"

// From src/Core/0x004C4D00_Multithreading_ScopedLock_ScopedLock.cpp
// FUNCTION: 0x004C4D00
Multithreading::ScopedLock::ScopedLock(void *mutex, bool lockNow)
{
    unk0 = 0;
    this->mutex = (Multithreading::Mutex *)mutex;
    if (lockNow == true)
    {
        if (this->mutex->Lock(-1) == true)
        {
            unk0 = 1;
        }
    }
}

// From src/Core/0x004C4D30_Multithreading_ScopedLock_ScopedLock.cpp
// FUNCTION: 0x004C4D30
Multithreading::ScopedLock::~ScopedLock()
{
    if (unk0 == 1)
    {
        while (!mutex->Unlock())
        {
        }
    }
}

// From src/Core/0x004C4D50_Multithreading_ScopedLock_Lock.cpp
// FUNCTION: 0x004C4D50
bool Multithreading::ScopedLock::Lock(int timeout)
{
    if (unk0 == 1)
        return true;
    bool r = mutex->Lock(0);
    if (!r)
        r = mutex->Lock(timeout);
    unk0 = r;
    return r;
}

// From src/Core/0x004C4D80_Multithreading_ScopedLock_Unlock.cpp
// FUNCTION: 0x004C4D80
bool Multithreading::ScopedLock::Unlock()
{
    if (!unk0)
        return false;
    if (!mutex->Unlock())
        return false;
    unk0 = false;
    return true;
}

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
