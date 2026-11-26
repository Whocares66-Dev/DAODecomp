// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxSprite.h"
#include "gfx/GFxAction.h"

// Returns the target GFxASCharacter from a GASFnCall (ThisPtr if it is an AS character, or Env->GetTarget() if null).
// FUNCTION: 0x00965630
static GFxASCharacter* GFx_CharacterGetTarget(const GASFnCall& fnArg)
{
    GFxASCharacter* spriteVar = NULL;
    if (fnArg.ThisPtr == NULL)
    {
        spriteVar = (GFxASCharacter*) fnArg.Env->GetTarget();
    }
    else
    {
        if (fnArg.ThisPtr->IsASCharacter())
        spriteVar = (GFxASCharacter*) fnArg.ThisPtr;
    }

    return spriteVar;
}

void GFxSprite::SpriteSwapDepths(const GASFnCall& fnArg)
{
    GFxASCharacter* charVar = GFx_CharacterGetTarget(fnArg);
    if (charVar == NULL || fnArg.NArgs < 1) return;

    GFxSprite* parentVar = (GFxSprite*)charVar->GetParent();
    const GASValue& argVar = fnArg.Arg(0);
    int depth2Var = 0;
    GFxASCharacter* targetVar = 0;
    GFxSprite* spriteVar = (charVar->IsSprite()) ? (GFxSprite*)charVar : 0;

    if (argVar.IsNumber())
    {
        depth2Var = ((int)argVar.ToNumber(fnArg.Env)) + 16384;
        if (depth2Var < 0)
            return;
        if (depth2Var > (2130690045 + 16384))
            return;
    }
    else
    {
        if (spriteVar)
        {
            GFxASCharacter* oldTargetVar = fnArg.Env->GetTarget();
            fnArg.Env->SetTarget(spriteVar);
            targetVar = fnArg.Env->FindTargetByValue(argVar);
            fnArg.Env->SetTarget(oldTargetVar);
        }
        else
            targetVar = fnArg.Env->FindTargetByValue(argVar);

        if (!targetVar || targetVar == charVar)
            return;
        if (parentVar != targetVar->GetParent())
            return;
        depth2Var = targetVar->GetDepth();
    }

    charVar->SetAcceptAnimMoves(0);

    if (parentVar && parentVar->DisplayList.SwapDepths(charVar->GetDepth(), depth2Var))
    {
        parentVar->SetDirtyFlag();
        if (targetVar)
            targetVar->SetAcceptAnimMoves(0);
    }
}
