// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDText.h"
#include <windows.h>
#include <string.h>
#pragma intrinsic(_ReadWriteBarrier)

extern "C" void _ReadWriteBarrier();

// From src/ThirdParty_LogitechLCD/0x0089B2C0_FUN_0089B2C0.cpp
// FUNCTION: 0x0089B2C0
CLCDText::~CLCDText()
{
    if (m_hFont)
    {
        DeleteObject(m_hFont);
        m_hFont = 0;
    }
}

// From src/ThirdParty_LogitechLCD/0x0089B350_FUN_0089B350.cpp
// FUNCTION: 0x0089B350
CLCDText::CLCDText()
{
    _ReadWriteBarrier();
    m_nTextLength = 0;
    m_hFont = NULL;
    // VC8 implements clear() by erasing the checked iterator range.
    m_sText.erase(m_sText.begin(), m_sText.end());
    m_crColor = RGB(255, 255, 255);
    m_bRecalcExtent = TRUE;
    ZeroMemory(&m_dtp, sizeof(m_dtp));
    m_dtp.cbSize = sizeof(m_dtp);
    m_nTextFormat = DT_LEFT | DT_NOPREFIX;
    _ReadWriteBarrier();
    m_nTextAlignment = DT_LEFT;
    ZeroMemory(&m_sizeVExtent, sizeof(m_sizeVExtent));
    ZeroMemory(&m_sizeHExtent, sizeof(m_sizeHExtent));
}
