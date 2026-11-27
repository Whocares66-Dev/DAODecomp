// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxSprite.h"

struct GetVarParams
{
    const GASString* pVarName;
    GASValue* pResult;
    const GTL::garray<GASWithStackEntry>* pWithStack;
    GFxASCharacter** ppLastTarget;
    GASValue* pOwner;
    UInt ExcludeFlags;
};

bool __fastcall FUN_0093CD50(const GASEnvironment* env, void*, const GetVarParams* pparams);

class StringTokenizer
{
    const char* Str;
    const char* const EndStr;
    const char* Delimiters;
    GASString Token;

public:
    StringTokenizer(GASStringContext* psc, const char* str, size_t strSize, const char* delim)
        : Str(str), EndStr(str + strSize), Delimiters(delim), Token(psc->GetBuiltin(GASBuiltin_empty_))
    {
    }
    const char* SetDelimiters(const char* delim)
    {
        Delimiters = delim;
        return delim;
    }
    bool NextToken(char* psep);
    const GASString& GetToken() const { return Token; }
};

static bool __declspec(noinline) GAS_IsRelativePathToken(GASStringContext* psc, const GASString& pathComponent)
{
    return (psc->GetBuiltin(GASBuiltin_dotdot_) == pathComponent ||
            psc->GetBuiltin(GASBuiltin__parent).CompareBuiltIn_CaseCheck(pathComponent, psc->IsCaseSensitive()));
}

// Resolves a dotted or slash-delimited ActionScript variable/target path in GASEnvironment.
// FUNCTION: 0x0093D340
bool __fastcall FUN_0093D340(const GASEnvironment* env, void*, const GetVarParams* pparams, bool onlyTargets, GASString* varName)
{
    if (pparams->pVarName->IsEmpty())
    {
        if (pparams->pResult)
            pparams->pResult->SetAsCharacter(env->GetTarget());
        return true;
    }

    GASValue current;
    bool currentFound = false;
    const char* p = pparams->pVarName->ToCStr();
    size_t length = pparams->pVarName->GetSize();
    static const char* onlySlashesDelim = ":/";
    static const char* const regularDelim = ":./";
    const char* delim = regularDelim;

    if (pparams->pOwner)
        pparams->pOwner->SetUndefined();
    if (pparams->ppLastTarget)
        *pparams->ppLastTarget = 0;

    if (*p == '/')
    {
        current.SetAsCharacter(env->GetTarget()->GetASRootMovie());
        currentFound = true;
        p++;
        length--;
        delim = onlySlashesDelim;
        if (pparams->pOwner)
            *pparams->pOwner = current;
    }
    else if (*p == '.')
    {
        delim = onlySlashesDelim;
    }

    StringTokenizer parser(env->GetSC(), p, length, delim);
    char sep = 0;

    bool first_token = true;
    while (parser.NextToken(&sep))
    {
        const GASString& token = parser.GetToken();

        if (token.GetSize())
        {
            if (varName)
            {
                *varName = token;
            }
            GASValue member;
            bool memberFound = false;
            if (current.IsCharacter() || (!currentFound && GAS_IsRelativePathToken(env->GetSC(), token)))
            {
                if (!currentFound)
                {
                    if (pparams->pWithStack && pparams->pWithStack->size() > 0)
                    {
                        GASObjectInterface* pobj = (*pparams->pWithStack)[pparams->pWithStack->size() - 1].GetObjectInterface();
                        if (pobj->IsASCharacter())
                            current.SetAsCharacter(pobj->ToASCharacter());
                    }
                    if (current.IsUndefined())
                        current.SetAsCharacter(env->GetTarget());
                    currentFound = true;
                }
                GFxASCharacter* pm = current.ToASCharacter(env)->GetRelativeTarget(token, first_token);
                if (pm)
                {
                    member.SetAsCharacter(pm);
                    memberFound = true;
                }
            }
            if (!memberFound)
            {
                if (!currentFound)
                {
                    GetVarParams rawParams;
                    rawParams.pVarName = &token;
                    rawParams.pResult = &member;
                    rawParams.pWithStack = pparams->pWithStack;
                    rawParams.ppLastTarget = 0;
                    rawParams.pOwner = 0;
                    rawParams.ExcludeFlags = 0;
                    memberFound = FUN_0093CD50(env, (void*)rawParams.pWithStack, &rawParams);
                }
                else
                {
                    if (!current.IsObject() && !current.IsCharacter() && !current.IsFunction())
                    {
                        member.SetUndefined();
                        memberFound = false;
                    }
                    else
                    {
                        GASObjectInterface* piobj = current.ToObjectInterface(env);
                        if (piobj)
                        {
                            memberFound = piobj->GetMember(const_cast<GASEnvironment*>(env), token, &member);
                            if (!memberFound)
                            {
                                member.SetUndefined();
                                memberFound = false;
                            }
                        }
                    }
                }
            }
            if (pparams->pOwner)
                *pparams->pOwner = current;
            if ((onlyTargets && !member.IsCharacter()) || !memberFound)
            {
                current.SetUndefined();
                currentFound = false;
                if (parser.NextToken(&sep))
                {
                    if (pparams->pOwner) pparams->pOwner->SetUndefined();
                    if (pparams->ppLastTarget) *pparams->ppLastTarget = 0;
                    if (varName) *varName = env->GetBuiltin(GASBuiltin_empty_);
                }
                break;
            }

            current = member;
            currentFound = memberFound;
        }
        if (delim == onlySlashesDelim)
        {
            if (sep == ':')
            {
                delim = parser.SetDelimiters(regularDelim);
                if (pparams->ppLastTarget && current.IsCharacter())
                    *pparams->ppLastTarget = current.ToASCharacter(env);
                goto next_token;
            }
        }
        else if (sep == '.')
        {
            if (pparams->ppLastTarget && current.IsCharacter())
                *pparams->ppLastTarget = current.ToASCharacter(env);
            goto next_token;
        }
        if (sep == '/')
        {
            delim = parser.SetDelimiters(onlySlashesDelim);
        }
next_token:
        first_token = false;
    }
    if (pparams->ppLastTarget && current.IsCharacter())
    {
        *pparams->ppLastTarget = current.ToASCharacter(env);
    }
    if (pparams->pOwner && (!pparams->pOwner->IsObject() && !pparams->pOwner->IsCharacter() && !pparams->pOwner->IsFunction()))
    {
        pparams->pOwner->SetUndefined();
    }
    if (!currentFound)
        return false;
    if (pparams->pResult)
        *pparams->pResult = current;
    return true;
}
