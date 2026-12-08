#pragma once
#include "Floaty.h"
class CCObject;

class IconFloaty : public Floaty
{
  public:
    IconFloaty();
    virtual void Init(bool announce, void *obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual void SetIcon(const ECBase::ECString *name);
    int unk4C;
};
