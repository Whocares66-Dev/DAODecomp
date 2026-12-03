// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDBitmap.h"
#include "CLCDBase.h"
#include <windows.h>

// From src/ThirdParty_LogitechLCD/0x0089B550_FUN_0089B550.cpp
// FUNCTION: 0x0089B550
CLCDBitmap::CLCDBitmap()
{
    m_hBitmap = NULL;
    m_dwROP = SRCCOPY;
}

void CLCDBitmap::SetBitmap(HBITMAP bitmap)
{
    m_hBitmap = bitmap;
}
