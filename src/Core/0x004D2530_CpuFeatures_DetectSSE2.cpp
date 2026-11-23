#include <excpt.h>

#include "CpuFeatures.h"

// FUNCTION: 0x004D2530
bool CpuFeatures::DetectSSE2()
{
    __asm {
        mov eax, 1
        cpuid
        test edx, 0x4000000
        jnz has
    }
    return false;
has:
    __try {
        __asm xorpd xmm0, xmm0
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        if (GetExceptionCode() == 0xc000001d)
            return false;
    }
    return true;
}
