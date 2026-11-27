// Destructs the sprite definition; when bit 0 of the flag argument is set, frees the object through GMemory.
#include "gfx/GMemory.h"

class GFxSpriteDef {
public:
    ~GFxSpriteDef();
    GFxSpriteDef* vfunction1(unsigned char flags);
};

// FUNCTION: 0x0096C6C0
GFxSpriteDef* GFxSpriteDef::vfunction1(unsigned char flags)
{
    this->GFxSpriteDef::~GFxSpriteDef();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
