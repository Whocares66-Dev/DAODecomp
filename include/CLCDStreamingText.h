#pragma once
// CLCDStreamingText: scrolling text made of CLCDText objects. RTTI base CLCDCollection (ctor 0x00899CA0 stores its
// vftable 0x00B31B44 and builds the std::list at +0x34), own vftable 0x00B31BB4 (27 slots).
// Size 0xA4: alloc 0xA4 before the constructor 0x0089A530 (site 0x00897F7D).
// The constructor builds the two wstrings (0x60, 0x7C: size at +0x14 and capacity 7 at +0x18 of each) and zeroes
// +0x98 and +0x9C; Initialize 0x0089A010 stores the rest.
#include "CLCDCollection.h"
#include <string>

class CLCDStreamingText : public CLCDCollection {
public:
    CLCDStreamingText();                              // 0x0089A530
    virtual ~CLCDStreamingText();                     // slot 0, 0x0089A510
    virtual HRESULT Initialize();                     // slot 1, 0x0089A010 (library name)
    virtual void SetOrigin(POINT);                    // slots 3 and 4, 0x0089A1A0 and 0x00899E20 (library names)
    virtual void SetOrigin(int, int);
    virtual void Show(BOOL);                          // slot 11, 0x00899E10 (a jump to CLCDCollection::Show 0x00899C40)
    virtual void ResetUpdate();                       // slot 14, 0x0089ABF0 (library name)
    virtual void OnDraw(CLCDGfx&);                    // slot 25, 0x0089AC50 (library name)
    virtual void OnUpdate(DWORD);                     // slot 26, 0x0089A000: stores arg - [+0x50] into +0x40

    int AddText(const wchar_t*);                      // 0x0089A800
    void RemoveAllText();                             // 0x0089A230
    void SetFontPointSize(int);                       // 0x00899ED0
    void SetFontWeight(int);                          // 0x00899F60
    void SetGapText(const wchar_t*);                  // 0x0089A780

protected:
    DWORD unk40;                                      // +0x40: OnUpdate stores (arg - unk50); Initialize zeroes it
    int unk44;                                        // +0x44: Initialize stores 0x7D0
    int unk48;                                        // +0x48: Initialize stores 7
    int unk4C;                                        // +0x4C: Initialize stores 7
    DWORD unk50;                                      // +0x50: Initialize stores the result of the timer call at 0x00ADA208
    int unk54;                                        // +0x54: Initialize zeroes it
    int unk58;                                        // +0x58: Initialize zeroes it
    void* unk5C;                                      // +0x5C: Initialize zeroes it
    std::wstring m_sGap;                              // +0x60 (0x1C): built by the constructor
    std::wstring m_sText;                             // +0x7C (0x1C): built by the constructor
    HFONT m_hFont;                                    // +0x98: Initialize stores GetStockObject(0x11) here
    int unk9C;                                        // +0x9C: the constructor zeroes it
    float fA0;                                        // +0xA0: Initialize stores 0.0f
};
typedef char CLCDStreamingText_size_0xA4[sizeof(CLCDStreamingText) == 0xA4 ? 1 : -1];
