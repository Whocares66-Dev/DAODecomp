// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDBitmap.h"
#include "CLCDBase.h"
#include "CLCDGfx.h"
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

void CLCDBitmap::OnDraw(CLCDGfx &rGfx)
{
    if (m_hBitmap)
    {
        HDC hCompatibleDC = CreateCompatibleDC(rGfx.GetHDC());
        HBITMAP hOldBitmap = (HBITMAP)SelectObject(hCompatibleDC, m_hBitmap);

        BitBlt(rGfx.GetHDC(), 0, 0, m_Size.cx, m_Size.cy, hCompatibleDC, m_ptLogical.x, m_ptLogical.y, m_dwROP);

        SelectObject(hCompatibleDC, hOldBitmap);
        DeleteDC(hCompatibleDC);
    }
}
