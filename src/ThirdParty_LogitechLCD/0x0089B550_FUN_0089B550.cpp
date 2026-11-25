// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
// The original retains base cleanup around scalar stores (FuncInfo EHFlags = 0).
#include "CLCDBase.h"
#include <windows.h>
class CLCDBitmap : public CLCDBase {
public:
    CLCDBitmap();
    virtual ~CLCDBitmap();
    void SetBitmap(HBITMAP);
    void SetROP(DWORD);
protected:
    virtual void OnDraw(CLCDGfx&);
    HBITMAP m_hBitmap;
    DWORD m_dwROP;
};

// Initializes the bitmap handle to null and selects the source-copy raster operation.
// FUNCTION: 0x0089B550
CLCDBitmap::CLCDBitmap()
{
    m_hBitmap = NULL;
    m_dwROP = SRCCOPY;
}

