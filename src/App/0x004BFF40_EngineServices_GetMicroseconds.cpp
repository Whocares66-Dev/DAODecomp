#include <windows.h>

__int64 __stdcall _allmul(__int64 a, __int64 b);
__int64 __stdcall _aulldiv(__int64 a, __int64 b);

class EngineServices {
public:
    __int64 GetMicroseconds();
    unsigned char pad0[0x10];
    LARGE_INTEGER performanceFrequency;
};

// FUNCTION: 0x004BFF40
__int64 EngineServices::GetMicroseconds()
{
    LARGE_INTEGER counter;
    if (QueryPerformanceCounter(&counter) == 1) {
        __int64 scaled = _allmul(counter.QuadPart, 1000000);
        return _aulldiv(scaled, performanceFrequency.QuadPart);
    }
    return 0;
}
