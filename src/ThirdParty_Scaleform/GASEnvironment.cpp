// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxObject.h"
#include "gfx/GFunctions.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxFunction.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxArray.h"
#include "dao_vc8_intrin.h"

unsigned int __cdecl gfc_sprintf(char *, unsigned int, const char *, ...);

// FUNCTION: 0x0091FA10 GASEnvironment::CreateConstString
extern GASString (GASEnvironment::*const MakeConstActionString)(const char *) const =
    &GASEnvironment::CreateConstString;

// FUNCTION: 0x0091FA50 GASEnvironment::CreateString
extern GASString (GASEnvironment::*const MakeActionString)(const GFxString &) const = &GASEnvironment::CreateString;

// FUNCTION: 0x00922FA0 GASEnvironment::GetTopIndex
extern int (GASEnvironment::*const EmitEnvironmentGetTopIndex)() const = &GASEnvironment::GetTopIndex;

// FUNCTION: 0x00924480 std::ghashset_entry<GASString,GASValue,GASStringHashFunctor>::clear

// FUNCTION: 0x0092A6A0 GASEnvironment::CreateString
extern GASString (GASEnvironment::*const MakeActionStringFromBytes)(const char *) const = &GASEnvironment::CreateString;

// FUNCTION: 0x0092FD10 GASEnvironment::CreateString
extern GASString (GASEnvironment::*const MakeActionStringFromWide)(const wchar_t *) const =
    &GASEnvironment::CreateString;

// FUNCTION: 0x00930C90
void GASEnvironment::SetTargetOnConstruct(GFxASCharacter *target)
{
    SetTarget(target);
    StringContext.pContext = target->GetGC();
}

// FUNCTION: 0x00930CC0
GFxLog *GASEnvironment::GetLog() const
{
    return Target->GetLog();
}

// FUNCTION: 0x00930CD0
bool GASEnvironment::IsVerboseAction() const
{
    return Target->GetMovieRoot()->VerboseAction;
}

// FUNCTION: 0x00930CF0
bool GASEnvironment::IsVerboseActionErrors() const
{
    return !Target->GetMovieRoot()->SuppressActionErrors;
}

__forceinline void GFxActionLogger::LogScriptMessageVarg(LogMessageType type, const char *format, va_list args)
{
    if (UseSuffix)
    {
        char buffer[256];
        strcpy_s(buffer, 256, format);
        if (buffer[strlen(buffer) - 1] == '\n')
            buffer[strlen(buffer) - 1] = 0;
        gfc_sprintf(buffer, 256, "%s : %s\n", buffer, LogSuffix);
        pLog->LogMessageVarg(type, buffer, args);
    }
    else
        pLog->LogMessageVarg(type, format, args);
}

// FUNCTION: 0x00930D10
GFxMovieRoot *GASEnvironment::GetMovieRoot() const
{
    return Target->GetMovieRoot();
}

// FUNCTION: 0x009333D0
void GASEnvironment::LogScriptError(const char *format, ...) const
{
    va_list args;
    va_start(args, format);
    if (pASLogger)
    {
        if (pASLogger->GetLog())
            pASLogger->LogScriptMessageVarg(Log_ScriptError, format, args);
    }
    else if (GetLog())
        GetLog()->LogMessageVarg(Log_ScriptError, format, args);
    va_end(args);
}

// FUNCTION: 0x00933510
void GASEnvironment::LogScriptWarning(const char *format, ...) const
{
    va_list args;
    va_start(args, format);
    if (pASLogger)
    {
        if (pASLogger->GetLog())
            pASLogger->LogScriptMessageVarg(Log_ScriptWarning, format, args);
    }
    else if (GetLog())
        GetLog()->LogMessageVarg(Log_ScriptWarning, format, args);
    va_end(args);
}

// FUNCTION: 0x00933730
bool GASEnvironment::FindOwnerOfMember(const GASString &varnameArg, GASValue *resultArg,
                                       const GTL::garray<GASWithStackEntry> *withStackArg) const
{
    GASSERT(strchr(varnameArg.ToCStr(), ':') == NULL);
    GASSERT(strchr(varnameArg.ToCStr(), '/') == NULL);
    GASSERT(strchr(varnameArg.ToCStr(), '.') == NULL);

    if (!resultArg)
        return false;

    if (withStackArg)
    {

        for (int iVar = (int)withStackArg->size() - 1; iVar >= 0; iVar--)
        {
            GASObjectInterface *objVar = (*withStackArg)[iVar].GetObjectInterface();
            if (objVar && objVar->HasMember(GetSC(), varnameArg, false))
            {

                if (objVar->IsASCharacter())
                    resultArg->SetAsCharacter((GFxASCharacter *)objVar);
                else
                    resultArg->SetAsObject((GASObject *)objVar);
                return true;
            }
        }
    }

    if (!Target)
        return false;
    if (Target->HasMember(GetSC(), varnameArg, false))
    {
        resultArg->SetAsCharacter(Target);
        return true;
    }

    GASObject *globalVar = GetGC()->pGlobal;
    if (globalVar && globalVar->HasMember(GetSC(), varnameArg, false))
    {
        resultArg->SetAsObject(globalVar);
        return true;
    }
    return false;
}

// FUNCTION: 0x00933850
GASLocalFrame *GASEnvironment::GetTopLocalFrame(int offset) const
{
    int count = LocalFrames.size() - offset;
    if (count)
        return LocalFrames[count - 1];
    return 0;
}

// FUNCTION: 0x00933870 GASEnvironment::ParsePath

// FUNCTION: 0x00933A40
GASFunctionRef GASEnvironment::GetConstructor(GASBuiltinType classNameArg)
{
    GASValue ctorVar;
    if (GetGC()->pGlobal->GetMemberRaw(GetSC(), GetBuiltin(classNameArg), &ctorVar) && ctorVar.IsFunction())
    {
        return ctorVar.ToFunction(this);
    }
    return 0;
}

// FUNCTION: 0x00933BA0 std::ghash_set<RecursionDescr>::clear

// FUNCTION: 0x00935650
GFxASCharacter *GASEnvironment::FindTargetByValue(const GASValue &value)
{
    if (value.GetType() == GASValue::CHARACTER)
        return value.ToASCharacter(this);
    if (value.GetType() == GASValue::STRING)
        return FindTarget(value.ToString(this));
    LogScriptError("Error: Invalid movie clip path; neither string nor object\n");
    return 0;
}

// FUNCTION: 0x009358D0 std::ghash_set<RecursionDescr>::find_index_core

// FUNCTION: 0x00935BE0 std::ghash_set<RecursionDescr>::find_index_core<void const *>
// FUNCTION: 0x00935070 std::ghash_set<GASValue>::find_index_core<GASString>

// FUNCTION: 0x009382C0
bool GASEnvironment::GetMember(GASObjectInterface *pobj, const GASString &name, GASValue *pval)
{
    bool rv = pobj->GetMember(this, name, pval);
    if (rv && pval->IsProperty())
    {
        GPtr<GFxASCharacter> pch = pobj->ToASCharacter();
        pval->GetPropertyValue(this, pch ? pch.GetPtr() : pobj, pval);
    }
    else if (pval->IsResolveHandler())
    {
        GASFunctionRef resolveHandler = pval->ToResolveHandler();
        Push(name);
        GPtr<GFxASCharacter> pch = pobj->ToASCharacter();
        pval->SetUndefined();
        resolveHandler.Invoke(GASFnCall(pval, pch ? pch.GetPtr() : pobj, this, 1, GetTopIndex()));
        Drop1();
        rv = true;
    }
    return rv;
}

// FUNCTION: 0x00938450
bool GASEnvironment::GetMember(GASObjectInterface *pobj, const GASValue &name, GASValue *pval)
{
    bool rv = pobj->GetMember(this, name, pval);
    if (rv && pval->IsProperty())
    {
        GPtr<GFxASCharacter> pch = pobj->ToASCharacter();
        pval->GetPropertyValue(this, pch ? pch.GetPtr() : pobj, pval);
    }
    else if (pval->IsResolveHandler())
    {
        GASFunctionRef resolveHandler = pval->ToResolveHandler();
        Push(name);
        GPtr<GFxASCharacter> pch = pobj->ToASCharacter();
        pval->SetUndefined();
        resolveHandler.Invoke(GASFnCall(pval, pch ? pch.GetPtr() : pobj, this, 1, GetTopIndex()));
        Drop1();
        rv = true;
    }
    return rv;
}

// FUNCTION: 0x00936650 std::ghash_set<GASValue>::set_raw_capacity

// FUNCTION: 0x00936EC0 GASEnvironment::Push<int>
template void GASEnvironment::Push<int>(const int &);

// FUNCTION: 0x00936EF0 GASEnvironment::Push<enum GASValue::type>
template void GASEnvironment::Push<GASValue::type>(const GASValue::type &);

// FUNCTION: 0x00936F20 GASEnvironment::Push<bool>
template void GASEnvironment::Push<bool>(const bool &);

// FUNCTION: 0x00936F50 GASEnvironment::Push<double>
template void GASEnvironment::Push<double>(const double &);

// FUNCTION: 0x00936F80 GASEnvironment::Push<GASString>
template void GASEnvironment::Push<GASString>(const GASString &);

// FUNCTION: 0x00937190 std::ghash_set<RecursionDescr>::add<node_ref>

// FUNCTION: 0x00938CB0
void GASEnvironment::RecursionGuardEnd(RecursionType typeArg, const void *trArg)
{
    GASSERT(int(typeArg) < int(RecursionGuards.size()));
    RecursionDescr *pVar;
    if ((pVar = RecursionGuards[typeArg].get(trArg)) != NULL)
    {
        GASSERT(pVar->CurLevel);
        if (--pVar->CurLevel == 0)
            RecursionGuards[typeArg].remove(trArg);
    }
    else
        GASSERT(0);
}

// FUNCTION: 0x009391B0
GASValue *GASEnvironment::FindLocal(const GASString &varnameArg)
{
    if (LocalFrames.size() > 0)
    {
        GPtr<GASLocalFrame> localFrameVar = GetTopLocalFrame();
        if (!localFrameVar)
            return 0;
        do
        {
            GASValue *trVar = localFrameVar->Variables.get_CaseCheck(varnameArg, IsCaseSensitive());
            if (trVar)
                return trVar;
            int version = (int)GetVersion();
            if (version >= 5 &&
                GetBuiltin(GASBuiltin_arguments).CompareBuiltIn_CaseCheck(varnameArg, IsCaseSensitive()))
                break;
            if (version >= 6 && GetBuiltin(GASBuiltin_super).CompareBuiltIn_CaseCheck(varnameArg, IsCaseSensitive()))
                break;
            localFrameVar = localFrameVar->PrevFrame;
        } while (localFrameVar);
    }
    return 0;
}

// Same-TU partner from GFxAction.cpp (VC8 intra-TU register/side-effect
// analysis)
GASObjectInterface *GASWithStackEntry::GetObjectInterface() const
{
    return IsObject ? (GASObjectInterface *)static_cast<GASObject *>(pObjectOrChar.GetPtr())
                    : (GASObjectInterface *)static_cast<GFxASCharacter *>(pObjectOrChar.GetPtr());
}

// FUNCTION: 0x00939400
bool GASEnvironment::RecursionGuardStart(RecursionType typeArg, const void *trArg, int maxRecursionAllowedArg)
{
    if (int(typeArg) >= int(RecursionGuards.size()))
    {
        RecursionGuards.resize(typeArg + 1);
    }
    RecursionDescr *pVar;
    if ((pVar = RecursionGuards[typeArg].get(trArg)) == NULL)
    {
        RecursionGuards[typeArg].set(trArg, RecursionDescr(maxRecursionAllowedArg));
    }
    else
    {
        if (pVar->CurLevel >= pVar->MaxRecursionLevel)
        {
            return false;
        }
        ++pVar->CurLevel;
    }
    return true;
}

// FUNCTION: 0x00939720
bool GASEnvironment::IsAvailable(const GASString &varnameArg, const GTL::garray<GASWithStackEntry> *withStackArg) const
{
    if (varnameArg.IsEmpty())
        return false;

    GFxASCharacter *targetVar = Target;
    GASString athVar(GetBuiltin(GASBuiltin_empty_));
    GASString varVar(GetBuiltin(GASBuiltin_empty_));
    GASValue valVar;
    GASStringContext *scVar = GetSC();

    GetVarParams params = {&varnameArg, &valVar, withStackArg, NULL, NULL, NoLogOutput};
    if (GetVariable(&params))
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
            GASObjectInterface *objVar = (*withStackArg)[iVar].GetObjectInterface();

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
        if (GetBuiltin(GASBuiltin_this) == varnameArg || GetBuiltin(GASBuiltin__root) == varnameArg ||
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
        const char *tailVar = 0;
        SInt levelVar = GFxMovieRoot::ParseLevelName(varnameArg.ToCStr(), &tailVar, IsCaseSensitive());
        if ((levelVar != -1) && !*tailVar)
        {
            if (Target->GetLevelMovie(levelVar))
                return true;
        }
    }

    GASObject *globalVar = GetGC()->pGlobal;
    if (globalVar && globalVar->GetMemberRaw(scVar, varnameArg, &valVar))
        return true;

    return false;
}

// Same-TU partners from GFxAction.cpp (VC8 c2.dll compiles whole TU bottom-up)
bool GASEnvironment::ParsePath(GASStringContext *scArg, const GASString &varPathArg, GASString *pathArg,
                               GASString *varArg)
{

    int colonIndexVar = -1;
    const char *cstrVar = varPathArg.ToCStr();
    const char *pVar;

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

static const char *GAS_NextSlashOrDot(const char *wordArg)
{
    for (const char *pVar = wordArg; *pVar; pVar++)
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

GFxASCharacter *GASEnvironment::FindTarget(const GASString &athArg, UInt excludeFlagsArg) const
{
    if (athArg.IsEmpty())
        return IsInvalidTarget ? NULL : Target;
    GASSERT(athArg.GetSize() > 0);

    GFxASCharacter *envVar = Target;
    GASSERT(envVar);

    const char *pVar = athArg.ToCStr();
    GASString subpartVar(GetBuiltin(GASBuiltin_empty_));

    if (*pVar == '/')
    {

        envVar = envVar->GetASRootMovie();
        pVar++;
    }
    bool first_callVar = true;
    for (;;)
    {
        const char *nextSlashVar = GAS_NextSlashOrDot(pVar);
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

inline __declspec(noinline) GPtr<GASObject> GASGlobalContext::GetPrototype(GASBuiltinType type) const
{
    const GPtr<GASObject> *pproto = Prototypes.get(type);
    if (!pproto)
    {
        ResolveFunctionName(GetBuiltin(type));
        pproto = Prototypes.get(type);
    }
    return pproto ? *pproto : GPtr<GASObject>();
}

// FUNCTION: 0x00939AB0
void GASEnvironment::SetVariableRaw(const GASString &varnameArg, const GASValue &valArg,
                                    const GTL::garray<GASWithStackEntry> *withStackArg)
{
    if (withStackArg)
    {

        for (int iVar = (int)withStackArg->size() - 1; iVar >= 0; iVar--)
        {
            GASObjectInterface *objVar = (*withStackArg)[iVar].GetObjectInterface();
            GASValue dummyVar;
            if (objVar && objVar->GetMember(this, varnameArg, &dummyVar))
            {

                objVar->SetMember(this, varnameArg, valArg);
                return;
            }
        }
    }

    GASValue *valueVar = FindLocal(varnameArg);
    if (valueVar)
    {

        *valueVar = valArg;
        return;
    }

    GASSERT(Target);
    Target->SetMember(this, varnameArg, valArg);
}

// FUNCTION: 0x00939BB0 GASStringHash<GASValue>::set_CaseCheck

// FUNCTION: 0x0093A830
void GASEnvironment::AddLocal(const GASString &name, const GASValue &value)
{
    GPtr<GASLocalFrame> frame = LocalFrames[LocalFrames.size() - 1];
    if (frame)
        frame->Variables.set_CaseCheck(name, value, IsCaseSensitive());
}

// FUNCTION: 0x0093A890
void GASEnvironment::DeclareLocal(const GASString &varnameArg)
{
    if (LocalFrames.size() == 0)
        return;
    if (!LocalFrames[LocalFrames.size() - 1])
        return;

    GASValue *valueVar = FindLocal(varnameArg);
    if (!valueVar)
    {

        GASSERT(varnameArg.GetSize() > 0);

        AddLocal(varnameArg, GASValue());
    }
    else
    {
    }
}

// FUNCTION: 0x0093A8F0
GASObject *GASEnvironment::OperatorNew(const GASFunctionRef &constructorArg, int nargsArg, int argsTopOffArg)
{
    GASValue newObjValVar;

    if (argsTopOffArg < 0)
        argsTopOffArg = GetTopIndex();

    if (nargsArg == 1 && constructorArg == GetConstructor(GASBuiltin_Object))
    {
        const GASValue &valVar = Top();
        GASValue objValVar;
        if (valVar.IsNumber() || valVar.IsBoolean() || valVar.IsString())
        {
            objValVar = PrimitiveToTempObject(0);
        }
        else if (valVar.IsObject() || valVar.IsCharacter())
        {
            objValVar = valVar;
        }
        if (!objValVar.IsUndefined())
        {
            GASObject *pobjVar = objValVar.ToObject(this);
            if (pobjVar)
                pobjVar->AddRef();
            return pobjVar;
        }
    }

    GPtr<GASObject> newObjVar;

    GASValue prototypeValVar;
    if (!constructorArg->GetMemberRaw(GetSC(), GetBuiltin(GASBuiltin_prototype), &prototypeValVar))
    {
        GPtr<GASObject> obj = GetGC()->GetPrototype(GASBuiltin_Object);
        prototypeValVar.SetAsObject(obj);
    }

    GASObject *pprotoVar = prototypeValVar.ToObject(this);
    GASFunctionRef ctorVar = constructorArg;
    GASValue ctorValVar;
    if (pprotoVar && pprotoVar->GetMemberRaw(GetSC(), GetBuiltin(GASBuiltin___constructor__), &ctorValVar))
    {
        if (ctorValVar.IsFunction() && !ctorValVar.ToFunction(this).IsNull())
        {
            ctorVar = ctorValVar.ToFunction(this);
        }
    }

    newObjVar = *ctorVar->CreateNewObject(this);
    if (newObjVar)
    {
        newObjVar->Set__proto__(GetSC(), prototypeValVar.ToObject(this));
        newObjVar->Set__constructor__(GetSC(), constructorArg);
    }
    else
    {
        GASString className = GetGC()->FindClassName(this, constructorArg.GetObjectPtr());
        GASString realClassName = GetGC()->FindClassName(this, ctorVar.GetObjectPtr());
        LogScriptError("Error: %s::CreateNewObject returned NULL during creation "
                       "of %s class instance.\n",
                       realClassName.ToCStr(), className.ToCStr());
        return NULL;
    }

    GASValue resultVar;
    GAS_Invoke(constructorArg, &resultVar, newObjVar.GetPtr(), this, nargsArg, argsTopOffArg, 0);
    newObjVar->AddRef();
    return newObjVar.GetPtr();
}

#ifdef GFC_XML_EXPOSED
#ifdef GFC_USE_XML
#endif
#endif

#ifdef GFC_OS_WIN32
#define snprintf _snprintf
#endif

#ifdef GFC_OS_WII
#pragma opt_usedef_mem_limit 250
#endif

// The two-argument local lookup: copies the value when both it and the
// destination exist.
static inline bool FindLocalValue(const GASEnvironment *env, const GASString &varname, GASValue *pvalue)
{
    const GASValue *plocal = env->FindLocal(varname);
    if (plocal && pvalue)
    {
        *pvalue = *plocal;
        return true;
    }
    return plocal != 0;
}

// Looks a simple (non-path) name up: with-stack objects, locals, 'arguments',
// 'super', 'this', the target's members, _root/_global/_levelN, then the global
// object.
// FUNCTION: 0x0093ACF0
GASObject *GASEnvironment::OperatorNew(GASObject *package, const GASString &className, int nargs, int argsTopOff)
{
    GASValue value;
    if (package->GetMember(this, className, &value) && value.IsFunction())
        return OperatorNew(value.ToFunction(this), nargs, argsTopOff);
    return 0;
}

// OperatorNew on the global object (the header names this overload OperatorNewRaw: an inline
// GPtr-returning OperatorNew with the same parameters takes the plain name).
// FUNCTION: 0x0093BD20
GASObject *GASEnvironment::OperatorNewRaw(const GASString &className, int nargs, int argsTopOff)
{
    return OperatorNew(GetGC()->pGlobal, className, nargs, argsTopOff);
}

// FUNCTION: 0x0093CC30
void GASEnvironment::SetLocal(const GASString &name, const GASValue &value)
{
    if (LocalFrames.size() && LocalFrames[LocalFrames.size() - 1])
    {
        GASValue *local = FindLocal(name);
        if (!local)
            AddLocal(name, value);
        else
            *local = value;
    }
}

// FUNCTION: 0x0093CD50
bool GASEnvironment::GetVariableRaw(const GetVarParams *pparams) const
{
    if (!pparams->pResult)
        return false;

    if (pparams->pOwner)
        *pparams->pOwner = 0;

    if (pparams->pWithStack)
    {
        for (int i = (int)pparams->pWithStack->size() - 1; i >= 0; i--)
        {
            GASObjectInterface *obj = (*pparams->pWithStack)[i].GetObjectInterface();

            if (obj == NULL)
            {
                return false;
            }

            if (obj && obj->GetMember(const_cast<GASEnvironment *>(this), *pparams->pVarName, pparams->pResult))
            {
                if (pparams->pOwner)
                {
                    if (obj->IsASCharacter())
                        pparams->pOwner->SetAsCharacter((GFxASCharacter *)obj);
                    else
                        pparams->pOwner->SetAsObject((GASObject *)obj);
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
                GASLocalFrame *pLocFr = GetTopLocalFrame(0);
                if (pLocFr)
                {
                    GASStringContext *psc = GetSC();
                    GPtr<GASArrayObject> pargArray = *new GASArrayObject(const_cast<GASEnvironment *>(this));
                    pargArray->Resize(pLocFr->CallNArgs);
                    for (int i = 0; i < pLocFr->CallNArgs; i++)
                        pargArray->SetElement(i, *pLocFr->GetArg(i));

                    const_cast<GASEnvironment *>(this)->AddLocal(psc->GetBuiltin(GASBuiltin_arguments),
                                                                 GASValue(pargArray.GetPtr()));
                    pargArray->SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_callee), pLocFr->CallValue0,
                                            GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete |
                                                GASPropFlags::PropFlag_ReadOnly);
                    pargArray->SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_caller), pLocFr->CallValue1,
                                            GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete |
                                                GASPropFlags::PropFlag_ReadOnly);
                    pparams->pResult->SetAsObject(pargArray);
                    return true;
                }
            }
            else if (GetVersion() >= 6)
            {
                if (GetBuiltin(GASBuiltin_super).CompareBuiltIn_CaseCheck(*pparams->pVarName, IsCaseSensitive()))
                {
                    GASLocalFrame *pLocFr = GetTopLocalFrame(0);
                    if (pLocFr && pLocFr->SuperThis)
                    {
                        GASObjectInterface *const iobj = pLocFr->SuperThis;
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

                            superObj =
                                *new GASSuperObject(proto->Get__proto__(), thisVal.ToObjectInterface(this), __ctor__);

                            pparams->pResult->SetAsObject(superObj);

                            const_cast<GASEnvironment *>(this)->SetLocal(GetBuiltin(GASBuiltin_super),
                                                                         *pparams->pResult);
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

    GASObject *global = GetGC()->pGlobal;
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

            const char *tail = 0;
            SInt level = GFxMovieRoot::ParseLevelName(pparams->pVarName->ToCStr(), &tail, IsCaseSensitive());
            if ((level != -1) && !*tail)
            {
                GFxASCharacter *lm = Target->GetLevelMovie(level);
                if (lm)
                {
                    pparams->pResult->SetAsCharacter(lm);
                    return true;
                }
                return false;
            }
        }
    }

    if (global && global->GetMember(const_cast<GASEnvironment *>(this), *pparams->pVarName, pparams->pResult))
    {
        if (pparams->pOwner)
            *pparams->pOwner = global;
        return true;
    }

    if (!(pparams->ExcludeFlags & NoLogOutput))
        LogAction("GetVariableRaw(\"%s\") failed, returning UNDEFINED.\n", pparams->pVarName->ToCStr());
    return false;
}

#pragma intrinsic(_ReadWriteBarrier)

namespace
{
class StringTokenizer
{
    const char *Str;
    const char *const EndStr;
    const char *Delimiters;
    GASString Token;

  public:
    StringTokenizer(GASStringContext *psc, const char *str, size_t strSize, const char *delim)
        : Str(str), EndStr(str + strSize), Delimiters(delim), Token(psc->GetBuiltin(GASBuiltin_empty_))
    {
    }
    const char *SetDelimiters(const char *delim)
    {
        Delimiters = delim;
        return delim;
    }
    bool NextToken(char *psep);
    const GASString &GetToken() const
    {
        return Token;
    }
};

} // namespace

static bool __declspec(noinline) GAS_IsRelativePathToken(GASStringContext *psc, const GASString &pathComponent)
{
    return (psc->GetBuiltin(GASBuiltin_dotdot_) == pathComponent ||
            psc->GetBuiltin(GASBuiltin__parent).CompareBuiltIn_CaseCheck(pathComponent, psc->IsCaseSensitive()));
}

// Resolves a dotted or slash-delimited ActionScript variable/target path in
// GASEnvironment.
// FUNCTION: 0x0093D340
bool __fastcall FUN_0093D340(const GASEnvironment *env, void *, const GASEnvironment::GetVarParams *pparams,
                             bool onlyTargets, GASString *varName)
{
    if (pparams->pVarName->IsEmpty())
    {
        if (pparams->pResult)
            pparams->pResult->SetAsCharacter(env->GetTarget());
        return true;
    }

    GASValue current;
    bool currentFound = false;
    const char *p = pparams->pVarName->ToCStr();
    size_t length = pparams->pVarName->GetSize();
    static const char *onlySlashesDelim = ":/";
    static const char *const regularDelim = ":./";
    const char *delim = regularDelim;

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
        const GASString &token = parser.GetToken();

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
                        GASObjectInterface *pobj =
                            (*pparams->pWithStack)[pparams->pWithStack->size() - 1].GetObjectInterface();
                        if (pobj->IsASCharacter())
                            current.SetAsCharacter(pobj->ToASCharacter());
                    }
                    if (current.IsUndefined())
                        current.SetAsCharacter(env->GetTarget());
                    currentFound = true;
                }
                GFxASCharacter *pm = current.ToASCharacter(env)->GetRelativeTarget(token, first_token);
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
                    GASEnvironment::GetVarParams rawParams;
                    rawParams.pVarName = &token;
                    rawParams.pResult = &member;
                    rawParams.pWithStack = pparams->pWithStack;
                    rawParams.ppLastTarget = 0;
                    rawParams.pOwner = 0;
                    rawParams.ExcludeFlags = 0;
                    memberFound = env->GetVariableRaw(&rawParams);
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
                        GASObjectInterface *piobj = current.ToObjectInterface(env);
                        if (piobj)
                        {
                            memberFound = piobj->GetMember(const_cast<GASEnvironment *>(env), token, &member);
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
                    if (pparams->pOwner)
                        pparams->pOwner->SetUndefined();
                    if (pparams->ppLastTarget)
                        *pparams->ppLastTarget = 0;
                    if (varName)
                        *varName = env->GetBuiltin(GASBuiltin_empty_);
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
    if (pparams->pOwner &&
        (!pparams->pOwner->IsObject() && !pparams->pOwner->IsCharacter() && !pparams->pOwner->IsFunction()))
    {
        pparams->pOwner->SetUndefined();
    }
    if (!currentFound)
        return false;
    if (pparams->pResult)
        *pparams->pResult = current;
    return true;
}

namespace
{
struct TryData
{
    const UByte *pData;
    __forceinline TryData(const UByte *p) : pData(p)
    {
    }
    __forceinline bool HasCatch() const
    {
        return (pData[0] & 1) != 0;
    }
    __forceinline bool HasFinally() const
    {
        return (pData[0] & 2) != 0;
    }
    __forceinline bool CatchInRegister() const
    {
        return (pData[0] & 4) != 0;
    }
    __forceinline UInt16 GetTrySize() const
    {
        return UInt16(pData[1] | (pData[2] << 8));
    }
    __forceinline UInt16 GetCatchSize() const
    {
        return UInt16(pData[3] | (pData[4] << 8));
    }
    __forceinline UInt16 GetFinallySize() const
    {
        return UInt16(pData[5] | (pData[6] << 8));
    }
    __forceinline UInt GetCatchRegister() const
    {
        return (HasCatch() && CatchInRegister()) ? UInt(pData[7]) : ~0u;
    }
};
} // namespace

static __forceinline void SetLocalReg(GASEnvironment *env, UInt reg, const GASValue &val)
{
    *env->LocalRegisterPtr(reg) = val;
}

static inline GASString GetCatchName(const TryData &td, GASEnvironment *penv)
{
    GASString name(penv->GetBuiltin(GASBuiltin_empty_));
    if (td.HasCatch() && !td.CatchInRegister())
        name = penv->CreateString((const char *)(td.pData + 7));
    return name;
}

// FUNCTION: 0x00942E40
int GASEnvironment::CheckExceptions(GASActionBuffer *pactionBuffer, int pc, int *ptryBlocksCount, GASValue *retval,
                                    const GTL::garray<GASWithStackEntry> &initialWithStack,
                                    GASActionBuffer::ExecuteType execType)
{
    bool caught;
    do
    {
        caught = false;
        if (!Exception.IsSet())
            return pc;

        int n = *ptryBlocksCount;
        while (n > 0 && !caught)
        {
            GASUnknown_00934B50 tb = PopTryBlock();
            --(*ptryBlocksCount);

            UInt topIdx = (UInt)GetTopIndex();
            if (topIdx > (UInt)tb.StackTop)
                Drop(topIdx - (UInt)tb.StackTop);

            TryData td((const UByte *)tb.pActionData);
            int tryStart;
            if (td.HasCatch())
            {
                UInt savedFrameTop = 0;
                GASValue *pexc;
                if (td.CatchInRegister())
                {
                    pexc = &Exception;
                    SetLocalReg(this, td.GetCatchRegister(), *pexc);
                }
                else
                {
                    savedFrameTop = GetLocalFrameTop();
                    GPtr<GASLocalFrame> prevFrame = GetTopLocalFrame(0);
                    GPtr<GASLocalFrame> newFrame = CreateNewLocalFrame();
                    newFrame->PrevFrame = prevFrame;
                    GASString varName(GetCatchName(td, this));
                    pexc = &Exception;
                    SetLocal(varName, *pexc);
                }
                pexc->SetUnset();
                tryStart = tb.StartPc;
                InFinally = 0;
                pactionBuffer->Execute(this, tryStart + td.GetTrySize(), td.GetCatchSize(), retval, initialWithStack,
                                       execType);
                caught = true;
                UInt finallySize = td.GetFinallySize();
                UInt trySize = td.GetTrySize();
                UInt catchSize = td.GetCatchSize();
                pc = finallySize + tryStart + trySize + catchSize;
                if (td.CatchInRegister())
                {
                    GASValue undefinedValue;
                    _ReadWriteBarrier();
                    *LocalRegisterPtr(td.GetCatchRegister()) = undefinedValue;
                }
                else
                {
                    SetLocalFrameTop(savedFrameTop);
                }
            }
            else
            {
                tryStart = tb.StartPc;
            }
            if (td.HasFinally())
            {
                UInt start = tryStart + td.GetTrySize() + td.GetCatchSize();
                InFinally = 1;
                pactionBuffer->Execute(this, start, td.GetFinallySize(), retval, initialWithStack, execType);
                InFinally = 0;
            }
            --n;
        }
    } while (caught);
    return (int)pactionBuffer->GetLength();
}

// Defining the destructor emits the scalar deleting destructor for the vftable.
GASEnvironment::~GASEnvironment()
{
}

// FUNCTION: 0x0096C8C0 GASEnvironment::`scalar deleting destructor'

// From src/ThirdParty_Scaleform/0x00981490_FUN_00981490.cpp
// FUNCTION: 0x00981490
void GASEnvironment::AddFrameBarrier()
{
    LocalFrames.push_back(0);
}

// From src/ThirdParty_Scaleform/0x009814D0_FUN_009814D0.cpp
// FUNCTION: 0x009814D0
void GASEnvironment::CallPush(const GASFunctionObject *funcObjArg)
{
    CallStack.Push(GPtr<GASFunctionObject>(const_cast<GASFunctionObject *>(funcObjArg)));
}

// FUNCTION: 0x00935A90 std::ghash_set<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_althashf,std::ghashset_entry<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf> >::set_raw_capacity
// FUNCTION: 0x00936DD0 std::garray<std::ghash_uncached<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> > >::resize_impl
// FUNCTION: 0x00938840 std::ghash_set<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_althashf,std::ghashset_entry<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf> >::set<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_ref>
