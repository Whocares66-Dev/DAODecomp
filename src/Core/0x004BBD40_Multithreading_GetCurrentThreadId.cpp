#include <windows.h>
namespace Multithreading {
int GetCurrentThreadId();
}
// FUNCTION: 0x004BBD40
int Multithreading::GetCurrentThreadId()
{
    return ::GetCurrentThreadId();
}
