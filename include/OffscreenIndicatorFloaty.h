#pragma once
#include "Floaty.h"
#include "CCObject.h"
#include "Stub.h"
#include "ActionBarFloaty.h"
class OffscreenIndicatorFloaty : public Floaty
{
  public:
    OffscreenIndicatorFloaty();
    virtual void Init(bool announce, void *obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual void Update(float dt);
    virtual void OnSignalDamage(void *creature);
    int pad4C;
    int unk50;
    int unk54;
};

// Compatibility names used by the consolidated owner source.
#define countdown1C unk1C
#define unk10 (reinterpret_cast<FloatyTarget *&>(Floaty::unk10))
