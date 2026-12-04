#pragma once
// CLCDBitmap: an LCD object that blits a bitmap. RTTI base CLCDBase, vftable
// 0x00B31CDC (27 slots). Size 0x3C: alloc 0x3C before the constructor
// 0x0089B550 (site 0x008980C7). The constructor runs CLCDBase's (0x008996B0),
// stores the vftable, zeroes +0x34 and stores 0x00CC0020 (SRCCOPY) at +0x38.
// Overrides: slot 0 destructor 0x0089B620 (scalar deleting), slot 25 OnDraw
// 0x0089B5B0; every other slot is CLCDBase's.
#include "CLCDBase.h"

class CLCDBitmap : public CLCDBase
{
  public:
    CLCDBitmap(); // 0x0089B550
    virtual ~CLCDBitmap()
    {
    } // slot 0, 0x0089B620 (inlined into scalar deleting dtor; no out-of-line ~CLCDBitmap in exe)
    void SetBitmap(HBITMAP bitmap); // the Logitech library's; the exe's copy is folded into 0x00587250

  protected:
    virtual void OnDraw(CLCDGfx &); // slot 25, 0x0089B5B0: tests +0x34, selects it into a DC
                                    // and blits with the ROP at +0x38
    HBITMAP m_hBitmap;              // +0x34: OnDraw skips when it is 0, passes it to
                                    // SelectObject (0x00ADA078)
    DWORD m_dwROP;                  // +0x38: constructor stores 0x00CC0020; OnDraw pushes it as
                                    // the last argument of the blit
};
typedef char CLCDBitmap_size_0x3C[sizeof(CLCDBitmap) == 0x3C ? 1 : -1];
