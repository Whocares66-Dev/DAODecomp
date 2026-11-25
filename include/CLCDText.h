#pragma once
// CLCDText: an LCD text object (vftable 0x00B31C2C). sizeof 0x8C (CLCDStreamingText::AddText 0x0089A800 allocates
// 0x8C before calling the constructor 0x0089B350); members and offsets from the constructor 0x0089B350 and the
// destructor 0x0089B2C0 (m_sText +0x34, m_hFont +0x50, ... m_sizeHExtent +0x84).
#include "CLCDBase.h"
#include <string>

class CLCDText : public CLCDBase {
public:
    CLCDText();                              // 0x0089B350
    virtual ~CLCDText();                     // slot 0, 0x0089B2C0
    virtual HRESULT Initialize();            // slot 1, 0x0089ADC0
    virtual void OnDraw(CLCDGfx&);           // slot 26, 0x0089B090

protected:
    std::wstring m_sText;                    // +0x34
    HFONT m_hFont;                           // +0x50
    COLORREF m_crColor;                      // +0x54
    unsigned m_nTextLength;                  // +0x58
    UINT m_nTextFormat;                      // +0x5C
    BOOL m_bRecalcExtent;                    // +0x60
    DRAWTEXTPARAMS m_dtp;                    // +0x64
    int m_nTextAlignment;                    // +0x78
    SIZE m_sizeVExtent, m_sizeHExtent;       // +0x7C, +0x84
};
typedef char CLCDText_size_0x8C[sizeof(CLCDText) == 0x8C ? 1 : -1];
