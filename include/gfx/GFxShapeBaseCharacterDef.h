#pragma once
// GFxShapeBaseCharacterDef: the intermediate base of GFxShapeCharacterDef (and
// so GFxMorphCharacterDef) and GFxConstShapeCharacterDef, from the exe's RTTI
// class hierarchy descriptors (both list GFxCharacterDef, GFxResource,
// GFxShapeBaseCharacterDef, GNewOverrideBase). It adds no members and no
// virtual functions of its own: the inlined loader constructor
// (GFxConstShapeCharacterDef 0x009117E0) writes no vftable for it, hence
// novtable.
#include "gfx/GFxCharacterDef.h"

class __declspec(novtable) GFxShapeBaseCharacterDef : public GFxCharacterDef
{
  public:
    GFxShapeBaseCharacterDef() throw()
    {
    }
};
