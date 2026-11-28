// Frees the morph character definition when bit 0 of the flag argument is set.
#include "gfx/GMemory.h"

class GFxMorphCharacterDef
{
  public:
    ~GFxMorphCharacterDef();
    GFxMorphCharacterDef *vfunction1(unsigned char flags);
};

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
