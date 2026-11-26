// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS /Iscratch/0x0096B210/include
#include "gfx/GFxSprite.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxCharacter.h"

// FUNCTION: 0x0096B210
void GFxSprite::FillTabableArray(GTL::garray<GPtr<GFxASCharacter> >& arrayArg, bool* tabIndexedArg, Bool3W tabChildrenArg)
{
    UInt nVar = DisplayList.GetCharacterCount();
    if (nVar == 0)
        return;

    if (!TabChildren.IsDefined() && !tabChildrenArg.IsDefined())
    {
        GASObject* protoVar = Get__proto__();
        if (protoVar)
        {
            GASValue valVar;
            if (protoVar->GetMemberRaw(ASEnvironment.GetSC(), ASEnvironment.CreateConstString("tabChildren"), &valVar))
                tabChildrenArg = valVar.ToBool(&ASEnvironment);
        }
    }

    if (TabChildren.IsFalse() || tabChildrenArg.IsFalse())
        return;

    for (UInt iVar = 0; iVar < nVar; iVar++)
    {
        GFxCharacter* chVar = DisplayList.GetCharacter(iVar);
        if (chVar != NULL && chVar->IsASCharacter() && chVar->GetVisible())
        {
            GPtr<GFxASCharacter> aschVar = chVar->ToASCharacter();
            if (aschVar->IsTabIndexed() && !(*tabIndexedArg))
            {
                arrayArg.resize(0);
                *tabIndexedArg = true;
            }
            if (aschVar->IsTabable() && (!(*tabIndexedArg) || aschVar->IsTabIndexed()))
                arrayArg.push_back(aschVar);
            aschVar->FillTabableArray(arrayArg, tabIndexedArg, tabChildrenArg);
        }
    }
}
