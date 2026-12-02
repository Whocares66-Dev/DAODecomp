#include <windows.h>

#undef Yield

// From src/Core/0x004BBD40_Multithreading_GetCurrentThreadId.cpp
namespace Multithreading
{
unsigned int GetCurrentThreadId();
}
// FUNCTION: 0x004BBD40
unsigned int Multithreading::GetCurrentThreadId()
{
    return ::GetCurrentThreadId();
}

namespace Multithreading
{
// FUNCTION: 0x004E6160
int Yield()
{
    return ::SwitchToThread();
}
} // namespace Multithreading

// From src/Core/0x004E6170_Multithreading_Sleep.cpp
// best attempt, score 4 (0 = match), Claude Haiku 5.5: Bytes match (0 bytes
// differ, 1 check). Only a reference-name complaint remains: the call to the
// kernel32 import at 0xada200 is flagged WRONG because the declaration is named
// ::Sleep (from windows.h) while the address library names it
// kernel32.dll!Sleep. ::Sleep is the true Win32 API name, so the library's
// 'kernel32.dll!Sleep' form cannot be written in C++. NAME: 0x004E6170 import
// 0x00ADA200 'kernel32.dll!Sleep' cannot be declared as a C++ name; the
// checker's name rule may need to accept the Win32 name Sleep for imports.

namespace Multithreading
{
void Sleep(unsigned int ms);
}

// FUNCTION: 0x004E6170
void Multithreading::Sleep(unsigned int ms)
{
    ::Sleep(ms);
}
