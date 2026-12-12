#pragma once
#include "Floaty.h"

class ActionBarFloaty : public Floaty
{
  public:
    ActionBarFloaty();
    virtual void Init(bool announce, CCObject *obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual void Update(float dt);
    float lastProgress;
    bool lastProgressWasInterrupted;
};
