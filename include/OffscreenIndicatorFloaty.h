#pragma once
#include "Floaty.h"
#include "CCObject.h"
#include "ActionBarFloaty.h"
class CCCreature;
class OffscreenIndicatorFloaty : public Floaty
{
  public:
    OffscreenIndicatorFloaty();
    virtual void Init(bool announce, CCObject *obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual void Update(float dt);
    virtual void OnSignalDamage(CCCreature *creature);
    int pad4C;
    int lastScreenX;
    int lastScreenY;
};
