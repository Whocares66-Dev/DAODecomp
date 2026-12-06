#include <intrin.h>
struct lgLcdConnectContextExW;
extern int g_lcdInitialized;
struct LcdFunctions
{
    int (*init)();
    unsigned long(__stdcall *deInit)();
    void *unk2[2];
    unsigned long(__stdcall *connectExW)(lgLcdConnectContextExW *);
    void *unk5;
    unsigned long(__stdcall *disconnect)(int);
};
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
        int (*f)() = static_cast<volatile LcdFunctions *>(g_lcdFunctions)->init;
        return f();
    }
    return 0x6ba;
}

extern int FUN_00908EB5();
// Shuts the LCD interface down when initialized: calls the library's slot 1,
// unloads it and clears the initialized flag.
// FUNCTION: 0x00908F9E
unsigned long __stdcall lgLcdDeInit()
{
    if (!g_lcdInitialized)
        return 0;
    unsigned long result = g_lcdFunctions->deInit();
    FUN_00908EB5();
    g_lcdInitialized = 0;
    return result;
}

// Forwards a wide-character LCD connection request when the library is
// initialized.
// From src/ThirdParty_LogitechLCD/0x00908FC5_FUN_00908FC5.cpp
// FUNCTION: 0x00908FC5
unsigned long __stdcall lgLcdConnectExW(lgLcdConnectContextExW *context)
{
    if (!g_lcdInitialized)
        return 0x426;

    LcdFunctions *table = g_lcdFunctions;
    return table->connectExW(context);
}

// From src/ThirdParty_LogitechLCD/0x00908FDE_lgLcdDisconnect.cpp
// FUNCTION: 0x00908FDE
unsigned long __stdcall lgLcdDisconnect(int connection)
{
    if (!g_lcdInitialized)
        return 0x426;
    LcdFunctions *p = g_lcdFunctions;
    return p->disconnect(connection);
}
#pragma optimize("", on)
