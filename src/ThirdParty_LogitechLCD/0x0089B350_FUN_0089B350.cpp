// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include <string>
#include "CLCDBase.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
extern "C" void _ReadWriteBarrier();
#include <string.h>
#pragma intrinsic(_ReadWriteBarrier)

class CLCDText : public CLCDBase {
public:
    CLCDText();
    virtual ~CLCDText();
    virtual HRESULT Initialize();
    virtual void OnDraw(CLCDGfx&);
private:
    std::wstring m_sText;
    HFONT m_hFont;
    COLORREF m_crColor;
    unsigned m_nTextLength;
    UINT m_nTextFormat;
    BOOL m_bRecalcExtent;
    DRAWTEXTPARAMS m_dtp;
    int m_nTextAlignment;
    SIZE m_sizeVExtent, m_sizeHExtent;
};

// Initializes the LCD text, font, drawing parameters and measured extents.
// FUNCTION: 0x0089B350
CLCDText::CLCDText() {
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
