#pragma once
// GASGlobalObject: the ActionScript global object. 0x34 bytes (the allocation
// at 0x0093BF84 calls the engine's Scaleform allocator 0x00419220 with 0x34,
// then the GASObject constructor 0x0099CBE0, then stores its own vftables:
// 0x00B4B15C at +0 and 0x00B4B0FC at +0x10, and the owner pointer at +0x30).
// RTTI bases: GASObject (+0), GRefCountBaseImpl, GASObjectInterface (+0x10).
// The primary vftable has 6 slots, all of them GASObject's (the deleting
// destructor 0x009C09F0 is GASObject's own), so no virtual is declared here.
#include "gfx/GFxObject.h"

class GASGlobalObject : public GASObject
{
  public:
    void *field_0x30; // +0x30: stored by the creator (0x0093BFB2) with its own
                      // `this` (the object whose +0x290 receives the global)
};
typedef char GASGlobalObject_size[sizeof(GASGlobalObject) == 0x34 ? 1 : -1];
