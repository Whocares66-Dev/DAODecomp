// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x0095B9C0
GFxCharacter *GFxShapeCharacterDef::CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id, GFxMovieDefImpl *)
{
    return new GFxGenericCharacter(this, parent, id);
}

// Shared ICF stub (0x0095B9C0).
GFxCharacter *GFxCharacterDef::CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id, GFxMovieDefImpl *)
{
    return new GFxGenericCharacter(this, parent, id);
}

// The tags live in the loader's tag memory: they are destroyed, not freed.
// FUNCTION: 0x0095BA00
void GFxTimelineDef::Frame::DestroyTags()
{
    for (UInt i = 0; i < TagCount; i++)
        pTagPtrList[i]->~GASExecuteTag();
    pTagPtrList = 0;
    TagCount = 0;
}
