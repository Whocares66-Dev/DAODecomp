#include "PCH/CorePCH.h"
#include "Multithreading/TaskQueue.h"
#include <windows.h>

// FUNCTION: 0x004E64D0
Multithreading::Semaphore::Semaphore(int initial, int maximum)
{
    handle = CreateSemaphoreW(NULL, initial, maximum, NULL);
}

// FUNCTION: 0x004E64F0
Multithreading::Semaphore::~Semaphore()
{
    CloseHandle(handle);
}

// FUNCTION: 0x004E6500
bool Multithreading::Semaphore::Wait(unsigned int timeout)
{
    DWORD result = WaitForSingleObject(handle, timeout);
    if (result > WAIT_TIMEOUT || result == WAIT_TIMEOUT || result != WAIT_OBJECT_0)
        return false;
    return true;
}

// FUNCTION: 0x004E6530
bool Multithreading::Semaphore::Release(long count)
{
    ReleaseSemaphore(handle, count, 0);
    return true;
}
