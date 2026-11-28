#pragma once

#include "CLCDBase.h"
#include <list>

class CLCDCollection : public CLCDBase
{
  public:
    CLCDCollection();
    virtual ~CLCDCollection();
    virtual void ResetUpdate();
    virtual void Show(BOOL);
    virtual void OnDraw(CLCDGfx &);
    virtual void OnUpdate(DWORD);

    void AddObject(CLCDBase *);
    CLCDBase *FUN_00897E10(int, int, unsigned, int, int);

  protected:
    std::list<CLCDBase *> m_Objects;
};
