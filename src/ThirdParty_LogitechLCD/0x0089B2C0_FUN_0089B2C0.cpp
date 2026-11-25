// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include <string>
#include "CLCDBase.h"
#include <windows.h>

class CLCDText : public CLCDBase {
public:
    std::wstring m_sText;
    HFONT m_hFont;
    virtual ~CLCDText();
    virtual HRESULT Initialize();
    virtual void OnDraw(CLCDGfx&);
};

// Deletes the text object's font before its string and base are destroyed.
// FUNCTION: 0x0089B2C0
CLCDText::~CLCDText() {
    if (m_hFont) {
        DeleteObject(m_hFont);
        m_hFont = 0;
    }
}
