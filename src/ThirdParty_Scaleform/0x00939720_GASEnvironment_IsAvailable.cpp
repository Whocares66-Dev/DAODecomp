// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxPlayerImpl.h"


// Same-TU partner from GFxAction.cpp (VC8 intra-TU register/side-effect analysis)
GASObjectInterface* GASWithStackEntry::GetObjectInterface() const
{
    return IsObject ? (GASObjectInterface*) static_cast<GASObject*>(pObjectOrChar.GetPtr()) :
    (GASObjectInterface*) static_cast<GFxASCharacter*>(pObjectOrChar.GetPtr());
}


struct GASGetVariableParams
{
    const GASString* pVarName;
    GASValue* pResult;
    const GTL::garray<GASWithStackEntry>* pWithStack;
    GFxASCharacter** ppNewTarget;
    GASValue* pOwner;
    UInt ExcludeFlags;

    __forceinline GASGetVariableParams(const GASString& varname, GASValue* presult,
        const GTL::garray<GASWithStackEntry>* pwithStack,
        GFxASCharacter** ppnewTarget, GASValue* powner, UInt excludeFlags)
        : pVarName(&varname), pResult(presult), pWithStack(pwithStack),
          ppNewTarget(ppnewTarget), pOwner(powner), ExcludeFlags(excludeFlags)
    {}
};

bool __fastcall FUN_00933650(const GASEnvironment* env, const GASGetVariableParams* unused, const GASGetVariableParams* params);

// FUNCTION: 0x00939720
bool GASEnvironment::IsAvailable(const GASString& varnameArg, const GTL::garray<GASWithStackEntry>* withStackArg) const
{
    if (varnameArg.IsEmpty())
        return false;

    GFxASCharacter* targetVar = Target;
    GASString athVar(GetBuiltin(GASBuiltin_empty_));
    GASString varVar(GetBuiltin(GASBuiltin_empty_));
    GASValue valVar;
    GASStringContext* scVar = GetSC();

    GASGetVariableParams params(varnameArg, &valVar, withStackArg, NULL, NULL, NoLogOutput);
    if (FUN_00933650(this, &params, &params))
        return true;

    if (ParsePath(scVar, varnameArg, &athVar, &varVar))
    {
        if ((targetVar = FindTarget(athVar, NoLogOutput)) == 0)
            return 0;
        return targetVar->GetMemberRaw(scVar, varVar, &valVar);
    }

    if (withStackArg)
    {
        for (int iVar = (int)withStackArg->size() - 1; iVar >= 0; iVar--)
        {
            GASObjectInterface* objVar = (*withStackArg)[iVar].GetObjectInterface();

            if (objVar && objVar->GetMemberRaw(scVar, varnameArg, &valVar))
                return true;
        }
    }

    if (FindLocal(varnameArg))
        return true;
    if (Target && Target->GetMemberRaw(scVar, varnameArg, &valVar))
        return true;

    if (IsCaseSensitive())
    {
        if (GetBuiltin(GASBuiltin_this) == varnameArg ||
            GetBuiltin(GASBuiltin__root) == varnameArg ||
            GetBuiltin(GASBuiltin__global) == varnameArg)
            return true;
    }
    else
    {
        varnameArg.ResolveLowercase();
        if (GetBuiltin(GASBuiltin_this).CompareBuiltIn_CaseInsensitive_Unchecked(varnameArg) ||
            GetBuiltin(GASBuiltin__root).CompareBuiltIn_CaseInsensitive_Unchecked(varnameArg) ||
            GetBuiltin(GASBuiltin__global).CompareBuiltIn_CaseInsensitive_Unchecked(varnameArg))
            return true;
    }

    if (varnameArg[0] == '_')
    {
        const char* tailVar = 0;
        SInt levelVar = GFxMovieRoot::ParseLevelName(varnameArg.ToCStr(), &tailVar,
            IsCaseSensitive());
        if ((levelVar != -1) && !*tailVar)
        {
            if (Target->GetLevelMovie(levelVar))
                return true;
        }
    }

    GASObject* globalVar = GetGC()->pGlobal;
    if (globalVar && globalVar->GetMemberRaw(scVar, varnameArg, &valVar))
        return true;

    return false;
}

// Same-TU partners from GFxAction.cpp (VC8 c2.dll compiles whole TU bottom-up)
bool GASEnvironment::ParsePath(GASStringContext* scArg, const GASString& varPathArg, GASString* pathArg, GASString* varArg)
{

    int colonIndexVar = -1;
    const char* cstrVar = varPathArg.ToCStr();
    const char* pVar;

    if ((pVar = strchr(cstrVar, ':')) != 0)
    colonIndexVar = int(pVar - cstrVar);
    else
    {
        if ((pVar = strrchr(cstrVar, '.')) != 0)
        colonIndexVar = int(pVar - cstrVar);
        else
        {
            if ((pVar = strrchr(cstrVar, '/')) == 0)
            return false;
        }
    }

    if (colonIndexVar >= 0)
    *varArg = scArg->CreateString(varPathArg.ToCStr() + colonIndexVar + 1);
    else
    *varArg = scArg->GetBuiltin(GASBuiltin_empty_);

    if (colonIndexVar > 0)
    {
        if (varPathArg[colonIndexVar - 1] == '/')
        {

            colonIndexVar--;
        }
    }

    if (colonIndexVar >= 0)
    *pathArg = scArg->CreateString(varPathArg.ToCStr(), colonIndexVar);
    else
    *pathArg = varPathArg;

    return true;
}

static const char* GAS_NextSlashOrDot(const char* wordArg)
{
    for (const char* pVar = wordArg; *pVar; pVar++)
    {
        if (*pVar == '.' && pVar[1] == '.')
        {
            pVar++;
        }
        else if (*pVar == '.' || *pVar == '/')
        {
            return pVar;
        }
    }

    return NULL;
}

class StringTokenizer
{
    const char* Str;
    const char* const EndStr;
    const char* Delimiters;
    GASString Token;

    bool IsDelimiter(int chArg) const
    {
        return strchr(Delimiters, chArg) != 0;
    }

    const char* SkipDelimiters()
    {
        while (Str < EndStr) {
            if (!IsDelimiter(*Str))
            break;
            Str++;
        }
        return Str;
    }

    public:
    StringTokenizer(GASStringContext *scArg, const char* strArg, const char* delimArg) :
    Str(strArg), EndStr(strArg + strlen(strArg)), Delimiters(delimArg), Token(scArg->GetBuiltin(GASBuiltin_empty_))
    {
    }
    StringTokenizer(GASStringContext *scArg, const char* strArg, size_t strSizeArg, const char* delimArg) :
    Str(strArg), EndStr(strArg + strSizeArg), Delimiters(delimArg), Token(scArg->GetBuiltin(GASBuiltin_empty_))
    {
    }
    const char* SetDelimiters(const char* delimArg)
    {
        Delimiters = delimArg;
        return delimArg;
    }
    bool NextToken(char* sepArg)
    {
        if (Str >= EndStr) return false;
        const char* pTokenVar;

        pTokenVar = Str;

        while (Str < EndStr) {
            if (IsDelimiter(*Str))
            break;
            Str++;
        }
        *sepArg = *Str;

        if (pTokenVar != Str && Str <= EndStr)
        {
            size_t lastTokenSizeVar = (size_t)(Str - pTokenVar);
            Token = Token.GetManager()->CreateString(pTokenVar, lastTokenSizeVar);
        }
        else
        {
            Token = Token.GetManager()->CreateEmptyString();
        }

        ++Str;
        return true;
    }

    const GASString& GetToken() const { return Token; }

    StringTokenizer& operator=(const StringTokenizer&) { return *this; }
};

// Same-TU partner from GFxAction.cpp: 0x00930DB0
static bool GAS_IsRelativePathToken(GASStringContext* scArg, const GASString& athComponentArg)
{

    return (scArg->GetBuiltin(GASBuiltin_dotdot_) == athComponentArg ||
    scArg->GetBuiltin(GASBuiltin__parent).CompareBuiltIn_CaseCheck(athComponentArg, scArg->IsCaseSensitive()));
}


GFxASCharacter* GASEnvironment::FindTarget(const GASString& athArg, UInt excludeFlagsArg) const
{
    if (athArg.IsEmpty())
    return IsInvalidTarget ? NULL : Target;
    GASSERT(athArg.GetSize() > 0);

    GFxASCharacter* envVar = Target;
    GASSERT(envVar);

    const char* pVar = athArg.ToCStr();
    GASString subpartVar(GetBuiltin(GASBuiltin_empty_));

    if (*pVar == '/')
    {

        envVar = envVar->GetASRootMovie();
        pVar++;
    }
    bool first_callVar = true;
    for (;;)
    {
        const char* nextSlashVar = GAS_NextSlashOrDot(pVar);
        if (nextSlashVar == pVar)
        {
            if (!(excludeFlagsArg & NoLogOutput))
            LogError("Error: invalid path '%s'\n", athArg.ToCStr());
            break;
        }
        else if (nextSlashVar)
        {

            subpartVar = CreateString(pVar, (size_t)(nextSlashVar - pVar));
        }
        else
        {
            subpartVar = CreateString(pVar);
        }

        if (subpartVar.GetSize())
        {

            envVar = envVar->GetRelativeTarget(subpartVar, first_callVar);
        }

        if (envVar == NULL || nextSlashVar == NULL)
        {
            break;
        }

        pVar = nextSlashVar + 1;
        first_callVar = false;
    }
    return envVar;
}

