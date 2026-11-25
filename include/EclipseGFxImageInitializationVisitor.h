#pragma once
// EclipseGFxImageInitializationVisitor: a Scaleform resource visitor the GUI creates on the stack (the vftable 0x00AF5410
// is stored once, at 0x00514A30, into a local; nothing else is stored in it). RTTI base GFxMovieDef::ResourceVisitor
// (hierarchy: this, GFxMovieDef::ResourceVisitor, GFxFileConstants). vftable 0x00AF5410, 2 slots: the scalar deleting
// destructor 0x00510830 (the base's) and Visit 0x005110B0 (ret 0x10: four arguments; `this` is never read, so the class
// adds no members: size = the base's, the vftable pointer).
#include "gfx/GFxPlayer.h"

class EclipseGFxImageInitializationVisitor : public GFxMovieDef::ResourceVisitor
{
public:
    virtual void Visit(GFxMovieDef* pmovieDef, GFxResource* presource, GFxResourceId rid, const char* pexportName);   // slot 1, 0x005110B0
};
