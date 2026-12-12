#pragma once
#include "Floaty.h"

// sizeof 0x50
class IconFloaty : public Floaty
{
  public:
    IconFloaty();
    virtual void Init(bool announce, CCObject *obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual void SetIcon(const ECBase::ECString *name);
};
