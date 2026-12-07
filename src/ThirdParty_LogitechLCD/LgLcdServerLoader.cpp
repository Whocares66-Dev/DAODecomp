#include <windows.h>

#include "lgLcdBitmapHeader.h"
#include "lgLcdDeviceDescExW.h"
#include "lgLcdOpenContext.h"
#include "LgLcdServerLoader.h"

struct lgLcdConnectContextExW;

// The interface table the LCD server's GetInterface returns.
struct LcdFunctions
{
    int (*init)();
    unsigned long(__stdcall *deInit)();
    void *reserved08[2];
    unsigned long(__stdcall *connectExW)(lgLcdConnectContextExW *);
    void *reserved14;
    unsigned long(__stdcall *disconnect)(int);
    void *reserved1C;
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
typedef LcdFunctions *(__stdcall *GetInterfaceProc)(int);

// The LCD server's library, its GetInterface entry and the path it was loaded from (read from the registry key).
HMODULE g_lcdServerModule;
GetInterfaceProc g_lcdGetInterfaceProc;
BYTE g_lcdServerBinaryPath[260];
LcdFunctions *g_lcdFunctions;
int g_lcdInitialized;
const char *g_lcdServerBinaryRegKey = "SOFTWARE\\Classes\\CLSID\\{FE750200-B72E-11d9-829B-0050DA1A72D3}\\ServerBinary";

#pragma optimize("s", on)
// Releases the loaded library and clears its associated state.
// From src/ThirdParty_LogitechLCD/0x00908EB5_FUN_00908EB5.cpp
// FUNCTION: 0x00908EB5
int FUN_00908EB5()
{
    if (g_lcdServerModule)
    {
        FreeLibrary(g_lcdServerModule);
        g_lcdServerModule = 0;
    }
    g_lcdFunctions = 0;
    return 1;
}

#pragma optimize("s", on)
#pragma optimize("y", off)
// Opens the registered library and retrieves its interface.
// From src/ThirdParty_LogitechLCD/0x00908ED7_FUN_00908ED7.cpp
// FUNCTION: 0x00908ED7
int FUN_00908ED7()
{
    HKEY key;
    DWORD type, size;
    int result = 0;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, g_lcdServerBinaryRegKey, 0, KEY_READ, &key) == ERROR_SUCCESS)
    {
        size = 260;
        if (RegQueryValueExA(key, 0, 0, &type, g_lcdServerBinaryPath, &size) == ERROR_SUCCESS &&
            (g_lcdServerModule = LoadLibraryA((char *)g_lcdServerBinaryPath)) != 0)
        {
            g_lcdGetInterfaceProc = (GetInterfaceProc)GetProcAddress(g_lcdServerModule, "GetInterface");
            if (g_lcdGetInterfaceProc)
            {
                g_lcdFunctions = g_lcdGetInterfaceProc(3);
                result = g_lcdFunctions != 0;
            }
            if (!result)
                FUN_00908EB5();
        }
        RegCloseKey(key);
    }
    return result;
}
#pragma optimize("", on)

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
        int (*f)() = g_lcdFunctions->init;
        return f();
    }
    return 0x6ba;
}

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

#pragma optimize("s", on)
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
