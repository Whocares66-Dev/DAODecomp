#include <windows.h>

extern "C" LONG WINAPI __CxxUnhandledExceptionFilter(EXCEPTION_POINTERS*);

// Installs the C++ unhandled exception filter.
// FUNCTION: 0x008F4040
int FUN_008F4040()
{
    SetUnhandledExceptionFilter(__CxxUnhandledExceptionFilter);
    return 0;
}
