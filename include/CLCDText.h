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
    virtual void OnDraw(CLCDGfx&);           // slot 25, 0x0089B090
    // slots 27..41 are CLCDText's own (the library names SetFont, SetFontPointSize, SetFontWeight, SetText, SetWordWrap,
    // SetAlignment; the others are named from what their bodies do: field +0x50, +0x38, +0x7C, +0x84, dtp +0x6C/+0x70)
    virtual void SetFont(LOGFONT&);                // slot 27, 0x0089ADF0
    virtual void SetFontFaceName(const wchar_t*);  // slot 28, 0x0089AE30
    virtual void SetFontPointSize(int);            // slot 29, 0x0089AEA0
    virtual void SetFontWeight(int);               // slot 30, 0x0089AF10
    virtual HFONT GetFont();                       // slot 31, 0x00875220 (folded)
    virtual void SetText(const wchar_t*);          // slot 32, 0x0089B4C0
    virtual const wchar_t* GetText();              // slot 33, 0x0089AFF0
    virtual void SetWordWrap(bool);                // slot 34, 0x0089AF70
    virtual SIZE& GetVExtent();                    // slot 35, 0x0089AFB0
    virtual SIZE& GetHExtent();                    // slot 36, 0x0089AFC0
    virtual void SetLeftMargin(int);               // slot 37, 0x0089AF90 (folded)
    virtual int GetLeftMargin();                   // slot 38, 0x0042F930 (folded)
    virtual void SetRightMargin(int);              // slot 39, 0x0089AFA0 (folded)
    virtual int GetRightMargin();                  // slot 40, 0x004FE900 (folded)
    virtual void SetAlignment(int);                // slot 41, 0x0089AFD0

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
