#include "PCH/CorePCH.h"
#include "Multithreading/Mutex.h"

// FUNCTION: 0x004CB280
Multithreading::Mutex::Mutex(bool recursive, int unused)
{
    if (InitializeCriticalSectionAndSpinCount(&criticalSection, 100))
    {
        this->recursive = recursive;
        this->lockCount = 0;
    }
}

// FUNCTION: 0x004CB2B0
bool Multithreading::Mutex::Lock(int timeout)
{
    if (TryEnterCriticalSection(&criticalSection) == 0)
    {
        if (timeout != -1)
        {
            return false;
        }
        EnterCriticalSection(&criticalSection);
    }
    if (recursive == 0 && lockCount > 0)
    {
        LeaveCriticalSection(&criticalSection);
        return false;
    }
    lockCount = lockCount + 1;
    return true;
}

// FUNCTION: 0x004CB300
bool Multithreading::Mutex::Unlock()
{
    lockCount = lockCount - 1;
    LeaveCriticalSection(&criticalSection);
    return true;
}

// FUNCTION: 0x004CB310
Multithreading::Mutex::~Mutex()
{
    while (lockCount > 0)
    {
        Unlock();
    }
    DeleteCriticalSection(&criticalSection);
}

// folded in the exe with Stub::NoOp_4 (0x00455850)
void Multithreading::Mutex::SetLockLevel(int)
{
}
