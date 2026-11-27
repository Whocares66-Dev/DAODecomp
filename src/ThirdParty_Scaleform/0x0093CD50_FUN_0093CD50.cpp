// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFunctions.h"

#include "gfx/GFxAction.h"
#include "gfx/GFxFunction.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxRandom.h"

#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxText.h"
#include "gfx/GFxColor.h"
#include "gfx/GFxTransform.h"
#include "gfx/GFxMatrix.h"
#include "gfx/GFxMovieClipLoader.h"
#include "gfx/GFxBitmapData.h"
#include "gfx/GFxPoint.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxColorTransform.h"
#include "gfx/GFxStage.h"

#include "gfx/GFxASString.h"
#include "gfx/GFxStringObject.h"

#include "gfx/GFxArray.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxBoolean.h"

#include "gfx/GFxTimers.h"

#include "gfx/GFxSoundObject.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxDate.h"
#include "gfx/GFxMouse.h"
#include "gfx/GFxExternalInterface.h"
#include "gfx/GFxSelection.h"
#include "gfx/GFxTextFormat.h"

#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxIMEManager.h"

#include "gfx/GFxFontResource.h"

#include "gfx/GFxCapabilities.h"
#include "gfx/GFxLoadVars.h"

#ifdef GFC_XML_EXPOSED
#ifdef GFC_USE_XML
#include "GFxASXmlNode.h"
#include "GFxASXml.h"
#endif
#endif

#include <stdio.h>
#include <stdlib.h>

#ifdef GFC_OS_WIN32
#define snprintf _snprintf
#endif

#ifdef GFC_OS_WII
#pragma opt_usedef_mem_limit 250
#endif

// The two-argument local lookup: copies the value when both it and the destination exist.
static inline bool FindLocalValue(const GASEnvironment* env, const GASString& varname, GASValue* pvalue)
{
    const GASValue* plocal = env->FindLocal(varname);
    if (plocal && pvalue)
    {
        *pvalue = *plocal;
        return true;
    }
    return plocal != 0;
}

// Looks a simple (non-path) name up: with-stack objects, locals, 'arguments', 'super', 'this', the target's members,
// _root/_global/_levelN, then the global object.
// FUNCTION: 0x0093CD50
bool GASEnvironment::GetVariableRaw(const GetVarParams* pparams) const
{
    if (!pparams->pResult) return false;

    if (pparams->pOwner)
        *pparams->pOwner = 0;

    if (pparams->pWithStack)
    {
        for (int i = (int)pparams->pWithStack->size() - 1; i >= 0; i--)
        {
            GASObjectInterface* obj = (*pparams->pWithStack)[i].GetObjectInterface();

            if (obj == NULL)
            {
                return false;
            }

            if (obj && obj->GetMember(const_cast<GASEnvironment*>(this), *pparams->pVarName, pparams->pResult))
            {
                if (pparams->pOwner)
                {
                    if (obj->IsASCharacter())
                        pparams->pOwner->SetAsCharacter((GFxASCharacter*) obj);
                    else
                        pparams->pOwner->SetAsObject((GASObject*) obj);
                }
                return true;
            }
        }
    }

    if (!(pparams->ExcludeFlags & IgnoreLocals))
    {
        if (FindLocalValue(this, *pparams->pVarName, pparams->pResult))
        {
            return true;
        }
        else if (GetVersion() >= 5)
        {
            if (GetBuiltin(GASBuiltin_arguments).CompareBuiltIn_CaseCheck(*pparams->pVarName, IsCaseSensitive()))
            {
                GASLocalFrame* pLocFr = GetTopLocalFrame(0);
                if (pLocFr)
                {
                    GASStringContext* psc = GetSC();
                    GPtr<GASArrayObject> pargArray = *new GASArrayObject(const_cast<GASEnvironment*>(this));
                    pargArray->Resize(pLocFr->CallNArgs);
                    for (int i = 0; i < pLocFr->CallNArgs; i++)
                        pargArray->SetElement(i, *pLocFr->GetArg(i));

                    const_cast<GASEnvironment*>(this)->AddLocal(psc->GetBuiltin(GASBuiltin_arguments), GASValue(pargArray.GetPtr()));
                    pargArray->SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_callee), pLocFr->CallValue0,
                        GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_ReadOnly);
                    pargArray->SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_caller), pLocFr->CallValue1,
                        GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_ReadOnly);
                    pparams->pResult->SetAsObject(pargArray);
                    return true;
                }
            }
            else if (GetVersion() >= 6)
            {
                if (GetBuiltin(GASBuiltin_super).CompareBuiltIn_CaseCheck(*pparams->pVarName, IsCaseSensitive()))
                {
                    GASLocalFrame* pLocFr = GetTopLocalFrame(0);
                    if (pLocFr && pLocFr->SuperThis)
                    {
                        GASObjectInterface* const iobj = pLocFr->SuperThis;
                        GPtr<GASObject> superObj;
                        GPtr<GASObject> proto = iobj->Get__proto__();

                        if (proto)
                        {
                            GASValue thisVal;
                            GetVarParams thisParams;
                            thisParams.pVarName = &GetBuiltin(GASBuiltin_this);
                            thisParams.pResult = &thisVal;
                            thisParams.pWithStack = pparams->pWithStack;
                            thisParams.ppLastTarget = 0;
                            thisParams.pOwner = 0;
                            thisParams.ExcludeFlags = 0;
                            GetVariable(&thisParams);

                            GASFunctionRef __ctor__ = proto->Get__constructor__(GetSC());

                            superObj = *new GASSuperObject(proto->Get__proto__(), thisVal.ToObjectInterface(this), __ctor__);

                            pparams->pResult->SetAsObject(superObj);

                            const_cast<GASEnvironment*>(this)->SetLocal(GetBuiltin(GASBuiltin_super), *pparams->pResult);
                            return true;
                        }
                    }
                }
            }
        }

        if (GetBuiltin(GASBuiltin_this).CompareBuiltIn_CaseCheck(*pparams->pVarName, IsCaseSensitive()))
        {
            pparams->pResult->SetAsCharacter(Target);
            return true;
        }
    }

    if (!Target)
        return false;
    if (Target->GetMemberRaw(GetSC(), *pparams->pVarName, pparams->pResult))
    {
        if (pparams->pOwner)
            *pparams->pOwner = Target;
        return true;
    }

    GASObject* global = GetGC()->pGlobal;
    if (!(pparams->ExcludeFlags & IgnoreContainers))
    {
        if (pparams->pVarName->GetLength() > 0 && (*pparams->pVarName)[0] == '_')
        {
            if (IsCaseSensitive())
            {
                if (GetBuiltin(GASBuiltin__root) == *pparams->pVarName)
                {
                    pparams->pResult->SetAsCharacter(Target->GetASRootMovie());
                    return true;
                }
                else if (GetBuiltin(GASBuiltin__global) == *pparams->pVarName)
                {
                    pparams->pResult->SetAsObject(global);
                    return true;
                }
            }
            else
            {
                if (GetBuiltin(GASBuiltin__root).CompareBuiltIn_CaseInsensitive(*pparams->pVarName))
                {
                    pparams->pResult->SetAsCharacter(Target->GetASRootMovie());
                    return true;
                }
                else if (GetBuiltin(GASBuiltin__global).CompareBuiltIn_CaseInsensitive(*pparams->pVarName))
                {
                    pparams->pResult->SetAsObject(global);
                    return true;
                }
            }

            const char* tail = 0;
            SInt level = GFxMovieRoot::ParseLevelName(pparams->pVarName->ToCStr(), &tail,
                IsCaseSensitive());
            if ((level != -1) && !*tail)
            {
                GFxASCharacter* lm = Target->GetLevelMovie(level);
                if (lm)
                {
                    pparams->pResult->SetAsCharacter(lm);
                    return true;
                }
                return false;
            }
        }
    }

    if (global && global->GetMember(const_cast<GASEnvironment*>(this), *pparams->pVarName, pparams->pResult))
    {
        if (pparams->pOwner)
            *pparams->pOwner = global;
        return true;
    }

    if (!(pparams->ExcludeFlags & NoLogOutput))
        LogAction("GetVariableRaw(\"%s\") failed, returning UNDEFINED.\n", pparams->pVarName->ToCStr());
    return false;
}
