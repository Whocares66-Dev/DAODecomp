#include "PCH/CorePCH.h"
#include "Multithreading/Mutex.h"

// From src/Core/0x004CB280_Multithreading_Mutex_Mutex.cpp
// FUNCTION: 0x004CB280
Multithreading::Mutex::Mutex(bool recursive, int unused)
{
    if (InitializeCriticalSectionAndSpinCount((LPCRITICAL_SECTION)this, 100))
    {
        this->recursive = recursive;
        this->lockCount = 0;
    }
}

// From src/Core/0x004CB2B0_Multithreading_Mutex_Lock.cpp
// FUNCTION: 0x004CB2B0
bool Multithreading::Mutex::Lock(int timeout)
{
    if (TryEnterCriticalSection((LPCRITICAL_SECTION)this) == 0)
    {
        if (timeout != -1)
        {
            return false;
        }
        EnterCriticalSection((LPCRITICAL_SECTION)this);
    }
    if (recursive == 0 && lockCount > 0)
    {
        LeaveCriticalSection((LPCRITICAL_SECTION)this);
        return false;
    }
    lockCount = lockCount + 1;
    return true;
}

// From src/Core/0x004CB300_Multithreading_Mutex_Unlock.cpp
// FUNCTION: 0x004CB300
bool Multithreading::Mutex::Unlock()
{
    lockCount = lockCount - 1;
    LeaveCriticalSection((LPCRITICAL_SECTION)this);
    return true;
}

// From src/Core/0x004CB310_Multithreading_Mutex_Mutex.cpp
// FUNCTION: 0x004CB310
Multithreading::Mutex::~Mutex()
{
    while (lockCount > 0)
    {
        Unlock();
    }
    DeleteCriticalSection((LPCRITICAL_SECTION)this);
}

// folded in the exe with Stub::NoOp_4 (0x00455850)
__declspec(noinline) void Multithreading::Mutex::SetLockLevel(int)
{
}
