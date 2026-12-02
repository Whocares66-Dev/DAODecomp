#pragma once
// GASGlobalObject: the ActionScript global object. 0x34 bytes (the allocation
// at 0x0093BF84 calls the engine's Scaleform allocator 0x00419220 with 0x34,
// then the GASObject constructor 0x0099CBE0, then stores its own vftables:
// 0x00B4B15C at +0 and 0x00B4B0FC at +0x10, and the owner pointer at +0x30).
// RTTI bases: GASObject (+0), GRefCountBaseImpl, GASObjectInterface (+0x10).
// The primary vftable has 6 slots, all of them GASObject's (the deleting
// destructor 0x009C09F0 is GASObject's own), while the secondary table overrides GetMember and SetMember.
#include "gfx/GFxObject.h"

class GASGlobalObject : public GASObject
{
  public:
    explicit GASGlobalObject(GASGlobalContext *context) : pGC(context)
    {
    }
    virtual bool GetMember(GASEnvironment *env, const GASString &name, GASValue *value); // 0x0093A640
    virtual bool SetMember(GASEnvironment *env, const GASString &name, const GASValue &value,
                           const GASPropFlags &flags = GASPropFlags()); // 0x0093A6A0

  private:
    GASGlobalContext *pGC;
};
typedef char GASGlobalObject_size[sizeof(GASGlobalObject) == 0x34 ? 1 : -1];
