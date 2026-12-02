// The original translation unit of the object 0x004D2480..0x004D2660 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original CpuFeatures translation unit, restored from the exe's layout:
// its object runs from 0x004D2480 to 0x004D2640, after the Messages object
// (Messages::FromText 0x004D2320) and before the WideStringStream object
// (0x004D2640), with the functions in this order (the two __except
// filter/handler funclets of each detector, 0x004D24DC/0x004D24EC and
// 0x004D258D/0x004D259D, come with their functions). tools/tu_extent.py
// 0x004D2600.
#include <excpt.h>
#include "CpuFeatures.h"
#include "WideStringStream.h"

template <> std::wostream &std::operator<<(std::wostream &, const wchar_t *);

// FUNCTION: 0x004D2480
bool CpuFeatures::DetectSSE()
{
    __asm {
        mov eax, 1
        cpuid
        test edx, 0x2000000
        jnz has
    }
    return false;
has:
    __try
    {
        __asm xorps xmm0, xmm0
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        if (GetExceptionCode() == 0xc000001d)
            return false;
    }
    return true;
}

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
    __try
    {
        __asm xorpd xmm0, xmm0
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        if (GetExceptionCode() == 0xc000001d)
            return false;
    }
    return true;
}

// FUNCTION: 0x004D25E0
void CpuFeatures::Detect()
{
    hasSSE = DetectSSE();
    hasSSE2 = DetectSSE2();
}

// FUNCTION: 0x004D2600
CpuFeatures::CpuFeatures() throw()
{
    Detect();
}

// FUNCTION: 0x004D2610
void *CpuFeatures::Get()
{
    static CpuFeatures s_instance;
    return &s_instance;
}

// FUNCTION: 0x004D2640
WideStringStream::~WideStringStream()
{
}

// Reads a number from the wide stream and keeps its low byte.
// FUNCTION: 0x004D29F0
std::wistream &__cdecl FUN_004D29F0(std::wistream &stream, unsigned char &value)
{
    unsigned int number = 0;
    stream >> number;
    value = (unsigned char)number;
    return stream;
}
