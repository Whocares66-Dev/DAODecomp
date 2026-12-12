#pragma once
#include "Floaty.h"

// sizeof 0x60
class ActionBarFloaty : public Floaty
{
  public:
    ActionBarFloaty();
    virtual void Init(bool announce, CCObject *obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual void Update(float dt);
    float lastProgress;              // +0x50
    bool lastProgressWasInterrupted; // +0x54
};
