#pragma once
// EclipseGFxImageInitializationVisitor: a GFxMovieDef::ResourceVisitor the game
// builds on the stack (0x00514A30 stores its vftable 0x00AF5410 into a local
// and passes it to the movie definition's VisitResources with mask 0x8006); it
// has no allocation and no member is ever stored, so only the vptr is proven
// and no size is asserted. RTTI bases: GFxMovieDef::ResourceVisitor (+0),
// GFxFileConstants. Vftable 2 slots: 0 the scalar deleting destructor
// 0x00510830 (the base's), 1 Visit 0x005110B0 (4 stack arguments, `ret 0x10`:
// it calls slot 2 of the resource, and when the result's class byte (& 0xFF00)
// is 0x100 calls through the object at the global 0x00C31650 (slot at +0xC8)
// and a member of the resource (+0xC)).
#include "gfx/GFxPlayer.h"

class EclipseGFxImageInitializationVisitor
    : public GFxMovieDef::ResourceVisitor {
public:
  virtual void Visit(GFxMovieDef *pmovieDef, GFxResource *presource,
                     GFxResourceId rid,
                     const char *pexportName); // slot 1, 0x005110B0
};
