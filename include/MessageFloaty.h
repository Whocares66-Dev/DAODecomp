#pragma once
#include "Floaty.h"

class MessageFloaty : public Floaty
{
  public:
    MessageFloaty();
    virtual void Init(bool announce, void *obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual bool HasStyle(int style);
    virtual void SetMessage(const ECBase::ECString *text, int style, unsigned int colour, float duration);
    int messageStyle;
};
