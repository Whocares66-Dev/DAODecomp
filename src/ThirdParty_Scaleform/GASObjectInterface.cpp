// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
#include "gfx/GFxSprite.h"

// FUNCTION: 0x009203E0 GASObjectInterface::Get__constructor__

// FUNCTION: 0x0099B5E0
GASObjectInterface::~GASObjectInterface()
{
}

// FUNCTION: 0x0099B7D0 GASObjectInterface::`scalar deleting destructor'

// FUNCTION: 0x0099ADB0
GFxSprite *GASObjectInterface::ToSprite()
{
    if (IsSprite())
        return static_cast<GFxSprite *>(this);
    return 0;
}
