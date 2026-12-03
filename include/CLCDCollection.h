#pragma once

#include "CLCDBase.h"
#include <list>

class CLCDBitmap;

class CLCDCollection : public CLCDBase
{
  public:
    CLCDCollection();
    virtual ~CLCDCollection();
    virtual void ResetUpdate();
    virtual void Show(BOOL);
    virtual void OnDraw(CLCDGfx &);
    virtual void OnUpdate(DWORD);

    BOOL AddObject(CLCDBase *);               // 0x00899DD0
    CLCDBase *FUN_00897E10(int, int, unsigned, int, int);
    CLCDBitmap *FUN_008980A0(int w, int h); // 0x008980A0

  protected:
    std::list<CLCDBase *> m_Objects;
};
