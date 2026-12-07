#pragma once
#include "Floaty.h"
class CCObject;

class IconFloaty : public Floaty
{
  public:
    IconFloaty();
    virtual void Init(bool announce, CCObject *obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual void SetIcon(const std::wstring *name);
    int unk4C;
};
