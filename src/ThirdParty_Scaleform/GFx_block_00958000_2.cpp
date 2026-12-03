// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxCharacter.h"

// From src/ThirdParty_Scaleform/0x00958480_FUN_00958480.cpp
// FUNCTION: 0x00958480
void GFxMovieRoot::ResolveStickyVariables(GFxASCharacter *pcharacter)
{
    const GASString &path = pcharacter->GetCharacterHandle()->GetNamePath();
    StickyVarNode *pnode = 0;
    if (!StickyVariables.get(path, &pnode))
        return;

    StickyVarNode *poldHead = pnode;
    StickyVarNode *pnewHead = 0;
    StickyVarNode *pnewTail = 0;

    while (pnode)
    {
        pcharacter->SetMember(pcharacter->GetASEnvironment(), pnode->Name, pnode->Value);

        StickyVarNode *pnext = pnode->pNext;
        if (pnode->Permanent)
        {
            if (!pnewHead)
                pnewHead = pnewTail = pnode;
            else
            {
                pnewTail->pNext = pnode;
                pnewTail = pnode;
            }
            pnode->pNext = 0;
        }
        else
        {
            delete pnode;
        }
        pnode = pnext;
    }

    if (pnewHead)
    {
        if (pnewHead != poldHead)
            StickyVariables.set(path, pnewHead);
    }
    else
    {
        StickyVariables.remove(path);
    }
}

// From src/ThirdParty_Scaleform/0x009585D0_FUN_009585D0.cpp
// FUNCTION: 0x009585D0
void GFxPlaceObject2::Read(GFxLoadProcess *p, GFxTagType tagType)
{
    GFxStream *pin = p->GetStream();
    Read(pin, tagType, p->GetVersion());
}
