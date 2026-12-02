// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"

// FUNCTION: 0x0094E9A0
bool GFxMovieRoot::InvokeAlias(const char *pmethodName, const InvokeAliasInfo &alias, GASValue *presult,
                               const char *pargFmt, va_list args)
{
    if (pLevel0Movie)
    {
        GPtr<GASObject> pthisObj = alias.ThisObject;
        GPtr<GFxASCharacter> pthisChar;
        if (alias.ThisChar)
            pthisChar = alias.ThisChar->ResolveCharacter(this);
        GASObjectInterface *pthis = pthisObj ? static_cast<GASObjectInterface *>(pthisObj.GetPtr())
                                             : static_cast<GASObjectInterface *>(pthisChar.GetPtr());
        GASEnvironment *penv = pLevel0Movie->GetASEnvironment();
        GASValue method(alias.Function);
        return GAS_InvokeParsed(method, presult, pthis, penv, pargFmt, args, pmethodName);
    }
    return false;
}
