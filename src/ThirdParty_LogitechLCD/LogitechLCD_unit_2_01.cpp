#include "lgLcdBitmapHeader.h"
#include "lgLcdDeviceDescExW.h"
#include "lgLcdOpenContext.h"

#pragma optimize("s", on)

struct LcdFunctions
{
    void *reserved00[8];
    unsigned long(__stdcall *enumerateExW)(int, int, lgLcdDeviceDescExW *);
    void *reserved24;
    unsigned long(__stdcall *open)(lgLcdOpenContext *);
    unsigned long(__stdcall *close)(int);
    unsigned long(__stdcall *readSoftButtons)(int, unsigned long *);
    unsigned long(__stdcall *updateBitmap)(int, const lgLcdBitmapHeader *, unsigned long);
    void *reserved38[9];
    unsigned long(__stdcall *setForeground)(int, int);
    unsigned long(__stdcall *request)(int, int, int);
};

int g_lcdInitialized;
extern LcdFunctions *g_lcdFunctions;

// Returns an error when uninitialized, otherwise forwards the request through
// slot 24.
// From src/ThirdParty_LogitechLCD/0x00908FF7_FUN_00908FF7.cpp
// FUNCTION: 0x00908FF7
unsigned long __stdcall FUN_00908FF7(int a, int b, int c)
{
    if (!g_lcdInitialized)
        return 0x426;
    LcdFunctions *table = g_lcdFunctions;
    return table->request(a, b, c);
}

// Returns an error when uninitialized, otherwise forwards three arguments.
// From src/ThirdParty_LogitechLCD/0x00909010_FUN_00909010.cpp
// FUNCTION: 0x00909010
unsigned long __stdcall lgLcdEnumerateExW(int connection, int index, lgLcdDeviceDescExW *description)
{
    if (!g_lcdInitialized)
        return 0x426;
    return g_lcdFunctions->enumerateExW(connection, index, description);
}

// Returns an error when uninitialized, otherwise forwards to the function
// table.
// From src/ThirdParty_LogitechLCD/0x00909029_FUN_00909029.cpp
// FUNCTION: 0x00909029
unsigned long __stdcall lgLcdOpen(lgLcdOpenContext *ctx)
{
    if (!g_lcdInitialized)
        return 0x426;
    LcdFunctions *p = g_lcdFunctions;
    return p->open(ctx);
}

// From src/ThirdParty_LogitechLCD/0x00909042_lgLcdClose.cpp
// FUNCTION: 0x00909042
unsigned long __stdcall lgLcdClose(int device)
{
    if (!g_lcdInitialized)
        return 0x426;

    LcdFunctions *functions = g_lcdFunctions;
    return functions->close(device);
}

// From src/ThirdParty_LogitechLCD/0x0090905B_lgLcdReadSoftButtons.cpp
// FUNCTION: 0x0090905B
unsigned long __stdcall lgLcdReadSoftButtons(int device, unsigned long *buttons)
{
    if (!g_lcdInitialized)
        return 0x426;
    LcdFunctions *table = g_lcdFunctions;
    return table->readSoftButtons(device, buttons);
}

// From src/ThirdParty_LogitechLCD/0x00909074_lgLcdUpdateBitmap.cpp
// FUNCTION: 0x00909074
unsigned long __stdcall lgLcdUpdateBitmap(int device, const lgLcdBitmapHeader *bitmap, unsigned long priority)
{
    if (!g_lcdInitialized)
        return 0x426;
    LcdFunctions *p = g_lcdFunctions;
    return p->updateBitmap(device, bitmap, priority);
}

// From src/ThirdParty_LogitechLCD/0x0090908D_lgLcdSetAsLCDForegroundApp.cpp
// FUNCTION: 0x0090908D
unsigned long __stdcall lgLcdSetAsLCDForegroundApp(int device, int foreground)
{
    if (!g_lcdInitialized)
        return 0x426;
    LcdFunctions *p = g_lcdFunctions;
    return p->setForeground(device, foreground);
}
