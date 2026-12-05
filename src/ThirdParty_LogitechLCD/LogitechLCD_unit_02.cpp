#include <intrin.h>
extern int g_lcdInitialized;
struct LcdFunctions;
extern LcdFunctions *g_lcdFunctions;
extern int FUN_00908ED7();
#pragma optimize("s", on)
// Initializes the LCD interface when available.
// From src/ThirdParty_LogitechLCD/0x00908F6F_FUN_00908F6F.cpp
// FUNCTION: 0x00908F6F
int FUN_00908F6F()
{
    if (g_lcdInitialized)
        return 0x4df;
    if (FUN_00908ED7())
    {
        g_lcdInitialized = 1;
        _ReadWriteBarrier();
        int (*f)() = *reinterpret_cast<int (*volatile *)()>(g_lcdFunctions);
        return f();
    }
    return 0x6ba;
}

extern int FUN_00908EB5();
struct LcdTable
{
    void *slot0;
    unsigned long(__stdcall *deInit)();
};
// Shuts the LCD interface down when initialized: calls the library's slot 1,
// unloads it and clears the initialized flag.
// FUNCTION: 0x00908F9E
unsigned long __stdcall lgLcdDeInit()
{
    if (!g_lcdInitialized)
        return 0;
    unsigned long result = ((LcdTable *)g_lcdFunctions)->deInit();
    FUN_00908EB5();
    g_lcdInitialized = 0;
    return result;
}
#pragma optimize("", on)
