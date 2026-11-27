#include "Multithreading/AtomicInt.h"
#include <windows.h>

// FUNCTION: 0x004EBB40
void Multithreading::AtomicInt::Exchange(LONG v)
{
    InterlockedExchange(&value, v);
}
