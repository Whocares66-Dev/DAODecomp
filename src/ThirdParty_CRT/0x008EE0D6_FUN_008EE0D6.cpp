#include <windows.h>

// Allocates a TLS index; the argument is unused.
// FUNCTION: 0x008EE0D6
DWORD __stdcall FUN_008EE0D6(void*)
{
    return TlsAlloc();
}
