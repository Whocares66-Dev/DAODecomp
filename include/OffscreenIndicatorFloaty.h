#pragma once
#include "Floaty.h"

// sizeof 0x60
class OffscreenIndicatorFloaty : public Floaty
{
  public:
    OffscreenIndicatorFloaty();
    virtual void Init(bool announce, CCObject *obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual void Update(float dt);
    virtual void OnSignalDamage(CCCreature *creature);
    int lastScreenX; // +0x50
    int lastScreenY; // +0x54
};
