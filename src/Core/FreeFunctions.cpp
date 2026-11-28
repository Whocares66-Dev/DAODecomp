#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"
#include <new>

// FUNCTION: 0x00413660
void *__cdecl operator new(size_t size)
{
    return ECMemory::Allocate(size, -1);
}

// FUNCTION: 0x004136C0
void __cdecl operator delete(void *memory) throw()
{
    ECMemory::Free(memory);
}

// From src/Core/0x004C0350_WideEqualNoCase.cpp
// Candidate for 0x004C0350 WideEqualNoCase.

// FUNCTION: 0x004C0350
bool WideEqualNoCase(const wchar_t *a, const wchar_t *b, unsigned count)
{
    unsigned i = 0;
    if (count > 0)
    {
        const wchar_t *pb = b;
        int off = (int)a - (int)pb;
        do
        {
            wchar_t ca = *(const wchar_t *)((const char *)pb + off);
            wchar_t cb = pb[0];
            if (ca != cb)
            {
                if ((unsigned short)(ca - 0x41) <= 0x19)
                {
                    ca = ca + 0x20;
                }
                if ((unsigned short)(cb - 0x41) <= 0x19)
                {
                    cb = cb + 0x20;
                }
                if (ca != cb)
                {
                    return false;
                }
            }
            ++i;
            ++pb;
        } while (i < count);
    }
    return true;
}

// From src/Core/0x004CA9A0_Crc32Wide.cpp
extern unsigned int g_crc32Table[256];

// FUNCTION: 0x004CA9A0
unsigned int Crc32Wide(void *data, int length)
{
    unsigned int crc = 0xFFFFFFFFu;
    unsigned int n = (unsigned int)(length * 2);
    if (n != 0)
    {
        unsigned char *p = (unsigned char *)data + 1;
        unsigned int count = ((n - 1) >> 1) + 1;
        do
        {
            crc = (crc >> 8) ^ g_crc32Table[(crc & 0xFF) ^ p[-1]];
            crc = (crc >> 8) ^ g_crc32Table[(crc & 0xFF) ^ p[0]];
            p += 2;
            --count;
        } while (count != 0);
    }
    return ~crc;
}

// From src/Core/0x0053DEF0_RandomUnitFloat.cpp
// Candidate for 0x0053DEF0 RandomUnitFloat. Check: python tools/daocheck.py
// <this file>

extern unsigned int g_randomState;

// FUNCTION: 0x0053DEF0
float RandomUnitFloat(void)
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return (float)(int)((g_randomState >> 0x10) & 0x7fff) * 3.0518509447574615e-05;
}

// From src/Core/0x0053DF70_RandomBelow.cpp
// Candidate for 0x0053DF70 RandomBelow.

extern unsigned int g_randomState;

// FUNCTION: 0x0053DF70
unsigned int RandomBelow(unsigned int param_1)
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return ((g_randomState >> 0x10) & 0x7fff) % param_1;
}

// From src/Core/0x007CD860_GetDoubleAtOffset.cpp
// Candidate for 0x007CD860 GetDoubleAtOffset. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

// FUNCTION: 0x007CD860
double __cdecl GetDoubleAtOffset(char *base, int offset)
{
    return *(double *)(base + offset);
}

// From src/Core/0x0069F8D0_ClampedUnitFloat_SetValue.cpp
class FloatSink
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetValue(float value);
};

#include "ClampedUnitFloat.h"

// FUNCTION: 0x0069F8D0
void ClampedUnitFloat::SetValue(float value)
{
    if (value != 0.0f && value != 1.0f)
    {
        unk14 = 0;
    }
    float r;
    if (value > 0.0f && value < 1.0f)
        r = value;
    else if (!(value > 0.0f))
        r = 0.0f;
    else
        r = 1.0f;
    reinterpret_cast<FloatSink *>(sink)->SetValue(r);
}

// From src/Core/0x0070A9B0_Rect_ContainsPointWithMargin.cpp
struct Rect
{
    int l, t, r, b;
    int ContainsPointWithMargin(int *point, int marginX, int marginY);
};

// FUNCTION: 0x0070A9B0
int Rect::ContainsPointWithMargin(int *point, int marginX, int marginY)
{
    if (point[0] >= l + marginX && point[0] < r - marginX + l)
    {
        if (point[1] >= t + marginY && point[1] < b - marginY + t)
        {
            return 1;
        }
    }
    return 0;
}
