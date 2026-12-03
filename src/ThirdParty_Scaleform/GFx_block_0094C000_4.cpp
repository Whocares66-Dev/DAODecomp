// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxAction.h"

// From src/ThirdParty_Scaleform/0x0094D950_FUN_0094D950.cpp
// FUNCTION: 0x0094D950
void GFxPlaceObject2::ExecuteWithPos(const GFxCharPosInfo &pos, GFxSprite *m, UInt createFrame)
{
    switch (PlaceType)
    {
    case Place_Add: {
        GASEnvironment *penv = m->GetASEnvironment();
        GASString name = !Name ? penv->GetBuiltin(GASBuiltin_empty_) : penv->CreateString(Name);
        m->AddDisplayObject(pos, name, EventHandlers, 0, TagType != GFxTag_PlaceObject, createFrame, true);
        break;
    }
    case Place_Move:
        m->MoveDisplayObject(pos);
        break;
    case Place_Replace: {
        GASEnvironment *penv = m->GetASEnvironment();
        GASString name = !Name ? penv->GetBuiltin(GASBuiltin_empty_) : penv->CreateString(Name);
        m->ReplaceDisplayObject(pos, name);
        break;
    }
    }
}
