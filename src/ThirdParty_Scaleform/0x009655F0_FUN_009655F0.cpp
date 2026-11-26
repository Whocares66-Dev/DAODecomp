// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxSprite.h"
#include "gfx/GFxAction.h"

// Returns the target GFxSprite from a GASFnCall (ThisPtr if it is a sprite, or Env->GetTarget() if null).
// FUNCTION: 0x009655F0
static GFxSprite* GFx_SpriteGetTarget(const GASFnCall& fnArg)
{
    GFxSprite* spriteVar = NULL;
    if (fnArg.ThisPtr == NULL)
    {
        spriteVar = (GFxSprite*) fnArg.Env->GetTarget();
    }
    else
    {
        if (fnArg.ThisPtr->IsSprite())
        spriteVar = (GFxSprite*) fnArg.ThisPtr;
    }

    return spriteVar;
}

void Keep_SpritePlay(const GASFnCall& fnArg)
{
    GFxSprite* spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL) return;
    spriteVar->SetPlayState(GFxMovie::Playing);
}

void Keep_SpriteStop(const GASFnCall& fnArg)
{
    GFxSprite* spriteVar = GFx_SpriteGetTarget(fnArg);
    if (spriteVar == NULL) return;
    spriteVar->SetPlayState(GFxMovie::Stopped);
}
