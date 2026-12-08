// The original translation unit of the object 0x004C4D00..0x004C4DA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Multithreading/ScopedLock.h"
namespace Multithreading { class Mutex; }

// From src/Core/0x004C4D00_Multithreading_ScopedLock_ScopedLock.cpp
// FUNCTION: 0x004C4D00
Multithreading::ScopedLock::ScopedLock(Multithreading::Mutex *mutex, bool lockNow)
{
    locked = 0;
    this->mutex = mutex;
    if (lockNow == true)
    {
        if (this->mutex->Lock(-1) == true)
        {
            locked = 1;
        }
    }
}

// From src/Core/0x004C4D30_Multithreading_ScopedLock_ScopedLock.cpp
// FUNCTION: 0x004C4D30
Multithreading::ScopedLock::~ScopedLock()
{
    if (locked == 1)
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
    if (locked == 1)
        return true;
    bool r = mutex->Lock(0);
    if (!r)
        r = mutex->Lock(timeout);
    locked = r;
    return r;
}

// From src/Core/0x004C4D80_Multithreading_ScopedLock_Unlock.cpp
// FUNCTION: 0x004C4D80
bool Multithreading::ScopedLock::Unlock()
{
    if (!locked)
        return false;
    if (!mutex->Unlock())
        return false;
    locked = false;
    return true;
}
