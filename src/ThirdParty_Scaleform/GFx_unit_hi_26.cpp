// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxDlist.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxAction.h"

// From src/ThirdParty_Scaleform/0x009DB0C0_FUN_009DB0C0.cpp
// FUNCTION: 0x009DB0C0
void GFxDisplayList::VisitMembers(GASObjectInterface::MemberVisitor *pvisitor, UInt visitFlags) const
{
    GUNUSED(visitFlags);
    for (UPInt i = 0; i < DisplayObjectArray.size(); ++i)
    {
        GFxCharacter *ch = DisplayObjectArray[i].pCharacter.GetPtr();
        if (ch->IsASCharacter() && !ch->GetName().IsEmpty())
        {
            pvisitor->Visit(ch->GetName(), GASValue(ch->ToASCharacter()), 0);
        }
    }
}
