// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDBitmap.h"
#include "CLCDCollection.h"
#include "lgLcdConnectContextExW.h"

#include <new>

// Creates a CLCDBitmap of the given size at origin 0,0 and adds it to the
// collection.
// From src/ThirdParty_LogitechLCD/0x008980A0_FUN_008980A0.cpp
// FUNCTION: 0x008980A0
CLCDBitmap *CLCDCollection::AddBitmap(int w, int h)
{
    CLCDBitmap *bmp = new CLCDBitmap;
    bmp->Initialize();
    bmp->SetOrigin(0, 0);
    bmp->SetSize(w, h);
    AddObject(bmp);
    return bmp;
}

#pragma optimize("s", on)

struct LcdFunctions
{
    void *unk0[4];
    unsigned long(__stdcall *connectExW)(lgLcdConnectContextExW *);
};

extern int g_lcdInitialized;
extern LcdFunctions *g_lcdFunctions;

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
