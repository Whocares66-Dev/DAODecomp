#include <windows.h>
namespace DirtySDK {
extern __int64 g_netTickQpcPerMs;
// FUNCTION: 0x004449C0
unsigned int NetTickQpc() {
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (unsigned int)(counter.QuadPart / g_netTickQpcPerMs);
}
}
