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
extern int DAT_00C3FAD4;
extern LcdFunctions *DAT_00C4DAE4;

// From src/ThirdParty_LogitechLCD/0x00908FDE_lgLcdDisconnect.cpp
// FUNCTION: 0x00908FDE
unsigned long __stdcall lgLcdDisconnect(int connection)
{
    if (!DAT_00C3FAD4)
        return 0x426;
    LcdFunctions *p = DAT_00C4DAE4;
    return p->disconnect(connection);
}
