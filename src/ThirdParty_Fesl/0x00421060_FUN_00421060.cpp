#include <windows.h>
extern "C" void __cdecl __debugbreak();
#pragma intrinsic(__debugbreak)

// Outputs a debug message and breaks into the debugger.
// FUNCTION: 0x00421060
void FUN_00421060(const char* message)
{
    OutputDebugStringA(message);
    __debugbreak();
    __assume(0);
}
