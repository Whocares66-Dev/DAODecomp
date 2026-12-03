#include "CLCDText.h"

// From src/ThirdParty_LogitechLCD/0x0089AFB0_CLCDText_GetVExtent.cpp
// FUNCTION: 0x0089AFB0
SIZE &CLCDText::GetVExtent()
{
    return m_sizeVExtent;
}

#include "CLCDText.h"

// From src/ThirdParty_LogitechLCD/0x0089AFC0_CLCDText_GetHExtent.cpp
// FUNCTION: 0x0089AFC0
SIZE &CLCDText::GetHExtent()
{
    return m_sizeHExtent;
}

#pragma optimize("s", on)
struct LcdFunctions
{
    void *unk0[6];
    unsigned long(__stdcall *disconnect)(int);
};
extern int g_lcdInitialized;
extern LcdFunctions *g_lcdFunctions;

// From src/ThirdParty_LogitechLCD/0x00908FDE_lgLcdDisconnect.cpp
// FUNCTION: 0x00908FDE
unsigned long __stdcall lgLcdDisconnect(int connection)
{
    if (!g_lcdInitialized)
        return 0x426;
    LcdFunctions *p = g_lcdFunctions;
    return p->disconnect(connection);
}
