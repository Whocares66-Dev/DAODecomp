#include <windows.h>
namespace GMemory { void __stdcall Free(void* ptr); }
extern long* DAT_00C3FB98;
// Releases the reference held by the global pointer.
// FUNCTION: 0x00AD9120
void FUN_00AD9120()
{
    long* ptr = DAT_00C3FB98;
    long count = InterlockedExchangeAdd(DAT_00C3FB98 + 2, -1) - 1;
    if (!count) GMemory::Free(ptr);
}
