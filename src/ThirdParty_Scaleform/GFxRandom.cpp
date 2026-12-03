// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
// GFxRandom: a multiply-with-carry generator over eight seed words, seeded by xorshift from the timer.
#include "gfx/GFxRandom.h"
#include "gfx/GTimer.h"

// The process-wide generator (constructed by the CRT initializer 0x00AD4600).
extern GFxRandom::Generator DAT_00C3FBE4;

// FUNCTION: 0x009B39E0
void GFxRandom::Generator::SeedRandom(UInt32 seed)
{
    UInt32 x = seed;
    for (int i = 0; i < Random_SeedCount; ++i)
    {
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        Q[i] = x;
    }
}

// FUNCTION: 0x009B3AB0
UInt32 GFxRandom::Generator::NextRandom()
{
    I = (I + 1) & 7;
    unsigned long long value = (unsigned long long)Q[I] * 0x2ab5245eULL + C;
    unsigned int sum = (unsigned int)(value >> 32) + (unsigned int)value;
    unsigned int high = (unsigned int)(value >> 32);
    C = high;
    if (sum < high)
    {
        ++sum;
        ++C;
    }
    unsigned int result = -2 - sum;
    Q[I] = result;
    return result;
}

// FUNCTION: 0x009B3B00
UInt32 GSTDCALL GFxRandom::NextRandom()
{
    return DAT_00C3FBE4.NextRandom();
}

// FUNCTION: 0x009B3B10
GFxRandom::Generator::Generator()
{
    C = 362436;
    I = Random_SeedCount - 1;
    SeedRandom((UInt32)GTimer::GetTicks());
}

GFxRandom::Generator DAT_00C3FBE4; // the shared generator GFxRandom::NextRandom draws from
