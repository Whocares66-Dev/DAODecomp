// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDText.h"
#include "CLCDGfx.h"
#include <windows.h>
#include <string.h>
#include <wchar.h>
#pragma hdrstop
#pragma intrinsic(_ReadWriteBarrier)

extern "C" void _ReadWriteBarrier();

// FUNCTION: 0x0089AE30
void CLCDText::SetFontFaceName(const wchar_t *name)
{
    if (name)
    {
        LOGFONTW font;
        memset(&font, 0, sizeof(font));
        GetObjectW(m_hFont, sizeof(font), &font);
        wcsncpy_s(font.lfFaceName, 32, name, 32);
        SetFont(font);
    }
}

// From src/ThirdParty_LogitechLCD/0x0089AFB0_CLCDText_GetVExtent.cpp
// FUNCTION: 0x0089AFB0
SIZE &CLCDText::GetVExtent()
{
    return m_sizeVExtent;
}

// From src/ThirdParty_LogitechLCD/0x0089AFC0_CLCDText_GetHExtent.cpp
// FUNCTION: 0x0089AFC0
SIZE &CLCDText::GetHExtent()
{
    return m_sizeHExtent;
}

// FUNCTION: 0x0089AFF0
const wchar_t *CLCDText::GetText()
{
    return m_sText.c_str();
}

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

HRESULT CLCDText::Initialize()
{
    m_hFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    if (m_hFont != NULL)
        SetFontPointSize(8);

    return (m_hFont != NULL) ? S_OK : E_OUTOFMEMORY;
}

void CLCDText::SetFont(LOGFONTW &lf)
{
    if (m_hFont)
    {
        DeleteObject(m_hFont);
        m_hFont = NULL;
    }

    m_hFont = CreateFontIndirectW(&lf);
    m_bRecalcExtent = TRUE;
}

void CLCDText::SetFontPointSize(int nPointSize)
{
    LOGFONTW lf;
    ZeroMemory(&lf, sizeof(lf));
    GetObjectW(m_hFont, sizeof(LOGFONTW), &lf);

    lf.lfHeight = -MulDiv(nPointSize, 96, 72);

    SetFont(lf);
}

void CLCDText::SetFontWeight(int nWeight)
{
    LOGFONTW lf;
    ZeroMemory(&lf, sizeof(lf));
    GetObjectW(m_hFont, sizeof(LOGFONTW), &lf);

    lf.lfWeight = nWeight;

    SetFont(lf);
}

HFONT CLCDText::GetFont()
{
    return m_hFont;
}

void CLCDText::SetText(const wchar_t *szText)
{
    if (szText && wcscmp(m_sText.c_str(), szText) != 0)
    {
        m_sText.assign(szText, wcslen(szText));
        m_nTextLength = m_sText.size();
        m_dtp.iLeftMargin = 0;
        m_dtp.iRightMargin = 0;
        m_bRecalcExtent = TRUE;
    }
}

void CLCDText::SetWordWrap(BOOL bEnable)
{
    if (bEnable)
        m_nTextFormat |= DT_WORDBREAK;
    else
        m_nTextFormat &= ~DT_WORDBREAK;
    m_bRecalcExtent = TRUE;
}

void CLCDText::SetLeftMargin(int nLeftMargin)
{
    m_dtp.iLeftMargin = nLeftMargin;
}

int CLCDText::GetLeftMargin()
{
    return m_dtp.iLeftMargin;
}

void CLCDText::SetRightMargin(int nRightMargin)
{
    m_dtp.iRightMargin = nRightMargin;
}

int CLCDText::GetRightMargin()
{
    return m_dtp.iRightMargin;
}

void CLCDText::SetAlignment(int nAlignment)
{
    m_nTextFormat &= ~m_nTextAlignment;
    m_nTextFormat |= nAlignment;
    m_nTextAlignment = nAlignment;
}

void CLCDText::DrawTextW(CLCDGfx &rGfx)
{
    RECT rBoundary = {0, 0, GetLogicalSize().cx, GetLogicalSize().cy};
    DrawTextExW(rGfx.GetHDC(), const_cast<wchar_t *>(m_sText.c_str()), static_cast<int>(m_nTextLength), &rBoundary,
                m_nTextFormat, &m_dtp);

    if (m_bInverted)
        InvertRect(rGfx.GetHDC(), &rBoundary);
}

void CLCDText::OnDraw(CLCDGfx &rGfx)
{
    if (GetBackgroundMode() == OPAQUE)
    {
        RECT rcClp = {0, 0, m_Size.cx, m_Size.cy};
        FillRect(rGfx.GetHDC(), &rcClp, (HBRUSH)GetStockObject(BLACK_BRUSH));

        RECT rcLog = {0, 0, m_sizeLogical.cx, m_sizeLogical.cy};
        FillRect(rGfx.GetHDC(), &rcLog, (HBRUSH)GetStockObject(BLACK_BRUSH));
    }

    if (m_nTextLength)
    {
        int nOldMapMode = SetMapMode(rGfx.GetHDC(), MM_TEXT);
        int nOldBkMode = SetBkMode(rGfx.GetHDC(), GetBackgroundMode());
        HFONT hOldFont = (HFONT)SelectObject(rGfx.GetHDC(), m_hFont);
        COLORREF crOldTextColor = SetTextColor(rGfx.GetHDC(), m_crColor);

        if (m_bRecalcExtent)
        {
            int nTextFormat;
            RECT rExtent;

            nTextFormat = (m_nTextFormat | DT_WORDBREAK | DT_CALCRECT);
            rExtent.left = rExtent.top = 0;
            rExtent.right = GetWidth();
            rExtent.bottom = GetHeight();
            DrawTextExW(rGfx.GetHDC(), const_cast<wchar_t *>(m_sText.c_str()), static_cast<int>(m_nTextLength),
                        &rExtent, nTextFormat, &m_dtp);
            m_sizeVExtent.cx = rExtent.right;
            m_sizeVExtent.cy = rExtent.bottom;

            nTextFormat = (m_nTextFormat | DT_CALCRECT);
            rExtent.left = rExtent.top = 0;
            rExtent.right = GetWidth();
            rExtent.bottom = GetHeight();
            DrawTextExW(rGfx.GetHDC(), const_cast<wchar_t *>(m_sText.c_str()), static_cast<int>(m_nTextLength),
                        &rExtent, nTextFormat, &m_dtp);
            m_sizeHExtent.cx = rExtent.right;
            m_sizeHExtent.cy = rExtent.bottom;

            m_bRecalcExtent = FALSE;
        }

        if (IsVisible())
            DrawTextW(rGfx);

        SetMapMode(rGfx.GetHDC(), nOldMapMode);
        SetTextColor(rGfx.GetHDC(), crOldTextColor);
        SetBkMode(rGfx.GetHDC(), nOldBkMode);
        SelectObject(rGfx.GetHDC(), hOldFont);
    }
}
