// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRefCount.h"

class GFxSprite;
template <> __forceinline GWeakPtr<GFxSprite>::operator GPtr<GFxSprite>();

#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"

template <> __forceinline GWeakPtr<GFxSprite>::operator GPtr<GFxSprite>()
{
    CheckProxy();
    return GPtr<GFxSprite>(pObject);
}

// FUNCTION: 0x00965B00
void GASMovieClipObject::commonInit()
{
    DynButtonHandlerCount = 0;
    HasButtonHandlers = 0;
}

// FUNCTION: 0x00966E00
bool GASMovieClipObject::ActsAsButton() const
{
    if ((DynButtonHandlerCount != 0) || HasButtonHandlers)
        return true;
    for (GASObject *protoVar = pProto; protoVar != 0; protoVar = protoVar->Get__proto__())
    {
        if (pProto->GetObjectType() == Object_MovieClipObject)
        {

            GASMovieClipProto *rotoVar = static_cast<GASMovieClipProto *>(protoVar);
            return rotoVar->ActsAsButton();
        }
    }
    return false;
}

// FUNCTION: 0x00966F30 GASMovieClipObject::GetSprite
GPtr<GFxSprite> (GASMovieClipObject::*EmitMovieClipSprite())()
{
    return &GASMovieClipObject::GetSprite;
}

// FUNCTION: 0x0096B120
void GASMovieClipObject::ForceShutdown()
{

    for (MemberHash::iterator iterVar = Members.begin(); iterVar != Members.end(); ++iterVar)
    {
        GASValue &valueVar = iterVar->second.Value;
        if (valueVar.IsFunction())
        {
            valueVar.V.FunctionValue.SetLocalFrame(0);
        }
    }
}

// FUNCTION: 0x0096C8E0
GASMovieClipObject::GASMovieClipObject(GASGlobalContext *gCtxtArg, GFxSprite *spriteArg) : pSprite(spriteArg)
{
    commonInit();
    GASStringContext *scVar = spriteArg->GetASEnvironment()->GetSC();
    Set__proto__(scVar, gCtxtArg->GetPrototype(GASBuiltin_MovieClip));
}
