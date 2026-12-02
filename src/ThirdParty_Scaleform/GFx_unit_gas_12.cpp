// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"

// FUNCTION: 0x0096C8E0
GASMovieClipObject::GASMovieClipObject(GASGlobalContext *gCtxtArg, GFxSprite *spriteArg) : pSprite(spriteArg)
{
    commonInit();
    GASStringContext *scVar = spriteArg->GetASEnvironment()->GetSC();
    Set__proto__(scVar, gCtxtArg->GetPrototype(GASBuiltin_MovieClip));
}
