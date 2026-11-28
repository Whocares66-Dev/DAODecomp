#include "Multithreading/AtomicInt.h"
#include <windows.h>

// FUNCTION: 0x004EBB40
void Multithreading::AtomicInt::Exchange(LONG v)
{
    InterlockedExchange(&value, v);
}

// FUNCTION: 0x004EBB50
int Multithreading::AtomicInt::PostDecrement()
{
    LONG r = InterlockedDecrement(&value);
    return r + 1;
}
