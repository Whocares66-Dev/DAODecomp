#include <windows.h>
extern int DAT_00c16d9c;
extern LONG DAT_00c16da4;

// Initializes a pointer to the shared object and increments its reference count.
// FUNCTION: 0x0090F280
int** __fastcall FUN_0090F280(int** p)
{
    *p = &DAT_00c16d9c;
    InterlockedExchangeAdd(&DAT_00c16da4, 1);
    return p;
}
