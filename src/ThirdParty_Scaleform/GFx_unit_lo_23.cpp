// Frees the morph character definition when bit 0 of the flag argument is set.
#include "gfx/GMemory.h"

class GFxMorphCharacterDef
{
  public:
    ~GFxMorphCharacterDef();
    GFxMorphCharacterDef *vfunction1(unsigned char flags);
};

// From src/ThirdParty_Scaleform/0x0095DD50_FUN_0095DD50.cpp
// FUNCTION: 0x0095DD50
GFxMorphCharacterDef *GFxMorphCharacterDef::vfunction1(unsigned char flags)
{
    this->GFxMorphCharacterDef::~GFxMorphCharacterDef();
    if (flags & 1)
    {
        GMemory::Free(this);
    }
    return this;
}
