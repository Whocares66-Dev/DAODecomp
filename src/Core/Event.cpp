#include "PCH/CorePCH.h"
#include "Multithreading/Event.h"
#include <windows.h>

// FUNCTION: 0x004E60D0
Multithreading::Event::Event(unsigned char manualReset, unsigned char initialState)
{
    handle = CreateEventW(NULL, initialState, manualReset, NULL);
}

// FUNCTION: 0x004E6100
bool Multithreading::Event::Set()
{
    if (SetEvent(handle) == 1)
        return true;
    return false;
}

// FUNCTION: 0x004E6110
bool Multithreading::Event::Reset()
{
    if (ResetEvent(handle) == 1)
        return true;
    return false;
}

// FUNCTION: 0x004E6120
bool Multithreading::Event::Wait(unsigned int timeoutMs)
{
    DWORD result = WaitForSingleObject(this->handle, timeoutMs);
    if (result == 0)
        return true;
    return false;
}

// FUNCTION: 0x004E6140
Multithreading::Event::~Event()
{
    Set();
    CloseHandle(handle);
}
