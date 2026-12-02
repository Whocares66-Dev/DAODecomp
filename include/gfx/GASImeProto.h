#ifndef INC_GASIMEPROTO_H
#define INC_GASIMEPROTO_H

// GASIme and GASImeProto (ActionScript's System.IME prototype).
//
// GASIme: RTTI base GASObject, vftable 0x00B54B2C (+0x10: 0x00B54ACC). Its 6
// slots are GASObject's (the same deleting destructor 0x009C09F0 serves both),
// so it adds nothing: size is GASObject's 0x30 (GASImeProto 0x4C = 0x30 + the
// 0x1C of prototype members, the same arithmetic as
// GASColorObject/GASColorProto).
//
// GASImeProto: RTTI base GASPrototype<GASIme,GASEnvironment> (vftable
// 0x00B54B48, +0x10 0x00B54B64), own vftable 0x00B54C24 (6 slots, +0x10
// 0x00B54BC4). Size 0x4C (alloc at 0x009CB1B3), constructor 0x009CB120: runs
// 0x009CAF70 (the prototype constructor), stores both vftables, installs the
// native table at 0x00B54960 through 0x009AC430.

#include "GFxAction.h"
#include "GFxObjectProto.h"

class GASIme : public GASObject
{
  public:
    GASIme()
    {
    }
    GASIme(GASStringContext *psc, GASObject *pprototype)
    {
        Set__proto__(psc, pprototype);
    }
};

class GASImeProto : public GASPrototype<GASIme, GASEnvironment>
{
  public:
    GASImeProto(GASStringContext *psc, GASObject *pprototype,
                const GASFunctionRef &constructor); // 0x009CB120
};

#endif
