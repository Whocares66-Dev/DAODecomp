// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxFunction.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxASString.h"
#include "gfx/GFxStringObject.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxBoolean.h"
#include "gfx/GFxLog.h"

#include <stdio.h>
#include <stdlib.h>

// FUNCTION: 0x00982C00
GASValue::GASValue(GFxASCharacter *characterArg)
{
    T.Type = CHARACTER;

    if (!characterArg)
        V.pCharHandle = 0;
    else if ((V.pCharHandle = characterArg->GetCharacterHandle()) != 0)
        V.pCharHandle->AddRef();
}

// FUNCTION: 0x00982C80
GASValue::GASValue(const GASFunctionRef &funcArg)
{
    T.Type = FUNCTION;
    V.FunctionValue.Init(funcArg);
}

// FUNCTION: 0x00982CA0
GFxASCharacter *GASValue::ToASCharacter(const GASEnvironment *envArg) const
{
    if (T.Type == CHARACTER && envArg)
    {
        if (V.pCharHandle)
            return V.pCharHandle->ResolveCharacter(envArg->GetMovieRoot());
    }
    return 0;
}

// FUNCTION: 0x00982D00
const GASString &GASValue::GetCharacterNamePath(GASEnvironment *envArg) const
{

    if (V.pCharHandle)
        if (V.pCharHandle->ResolveCharacter(envArg->GetMovieRoot()))
            return V.pCharHandle->GetNamePath();
    return envArg->GetBuiltin(GASBuiltin_empty_);
}

// FUNCTION: 0x00983430
GASValue &GASFnCall::Arg(int nArg) const
{
    GASSERT(nArg < NArgs);
    return Env->Bottom(FirstArgBottomIndex - nArg);
}

// FUNCTION: 0x00983C00
SInt32 GASValue::ToInt32(GASEnvironment *envArg) const
{
    if (T.Type == INTEGER)
    {
        return NV.Int32Value;
    }
    else
    {

        static const GASNumber UINT32MAX = GASNumber(~0u);
        static const GASNumber INT32MAX = GASNumber(1UL << 31) - 1;
        static const GASNumber INT32MIN = -GASNumber(1UL << 31);

        GASNumber vVar = ToNumber(envArg);
        if (vVar == 0 || GASNumberUtil::IsNaNOrInfinity(vVar))
            return 0;
        if (vVar >= INT32MIN && vVar <= INT32MAX)
            return (SInt32)vVar;

        GASNumber anvVar = floor(GTL::gabs(vVar));
        UInt32 uvVar = (UInt32)fmod(anvVar, UINT32MAX + 1);

        SInt32 rvVar = -SInt32(~0u - uvVar + 1);
        if (vVar < 0)
            rvVar = -rvVar;

        return rvVar;
    }
}

// FUNCTION: 0x00983CF0
UInt32 GASValue::ToUInt32(GASEnvironment *envArg) const
{
    if (T.Type == INTEGER)
    {
        return NV.UInt32Value;
    }
    else
    {

        static const GASNumber UINT32MAX = GASNumber(~0u);

        GASNumber vVar = ToNumber(envArg);
        if (vVar == 0 || GASNumberUtil::IsNaNOrInfinity(vVar))
            return 0;
        if (vVar >= 0 && vVar <= UINT32MAX)
            return (UInt32)vVar;

        GASNumber anvVar = floor(GTL::gabs(vVar));
        UInt32 uvVar = (UInt32)fmod(anvVar, UINT32MAX + 1);
        if (vVar < 0)
            uvVar = 0u - uvVar;
        return uvVar;
    }
}

GASFunctionRef GASValue::ToFunction() const
{
    if (T.Type == FUNCTION)
    {

        return GASFunctionRef(V.FunctionValue);
    }
    else
    {
        return GASFunctionRef();
    }
}

// FUNCTION: 0x00983DF0
void GASValue::ConvertToNumber(GASEnvironment *pEnvArg)
{
    SetNumber(ToNumber(pEnvArg));
}

void GASValue::ConvertToString(GASEnvironment *pEnvArg)
{
    GASString strVar = ToString(pEnvArg);
    DropRefs();
    T.Type = STRING;
    V.pStringNode = strVar.GetNode();
    V.pStringNode->AddRef();
}

// FUNCTION: 0x00983070
bool GASValue::GetPropertyValue(GASEnvironment *envArg, GASObjectInterface *thisArg, GASValue *valueArg) const
{
    if (IsProperty() && envArg)
    {
        if (!V.pProperty->GetterMethod.IsNull())
        {
            GASValue resultVar;
            V.pProperty->GetterMethod.Invoke(GASFnCall(&resultVar, thisArg, envArg, 0, 0));
            *valueArg = resultVar;
            return true;
        }
        else
        {
            if (envArg->IsVerboseActionErrors())
                envArg->LogScriptError("Error: getter method is null.");
        }
    }
    return false;
}

// FUNCTION: 0x00983E70
void GASValue::SetAsCharacterHandle(GFxCharacterHandle *charArg)
{
    if (T.Type != CHARACTER || V.pCharHandle != charArg)
    {
        DropRefs();
        T.Type = CHARACTER;
        V.pCharHandle = charArg;
        if (V.pCharHandle)
            V.pCharHandle->AddRef();
    }
}

// FUNCTION: 0x00983EA0
void GASValue::SetAsCharacter(GFxASCharacter *charArg)
{
    SetAsCharacterHandle(charArg ? charArg->GetCharacterHandle() : 0);
}

// FUNCTION: 0x00983ED0
void GASValue::SetAsFunction(const GASFunctionRefBase &funcArg)
{
    if (T.Type != FUNCTION || V.FunctionValue != funcArg)
    {
        DropRefs();
        T.Type = FUNCTION;
        V.FunctionValue.Init(funcArg);
    }
}

GFxLog *GASFnCall::GetLog() const
{
    return Env->GetLog();
}

bool GASFnCall::IsVerboseAction() const
{
    return Env->IsVerboseAction();
}

bool GASFnCall::CheckThisPtr(UInt typeArg, const char *classNameArg, const char *srcfileArg, int lineArg) const
{
    if (!ThisPtr || ThisPtr->GetObjectType() != (GASObjectInterface::ObjectType)typeArg)
    {
#ifdef GFC_BUILD_DEBUG
        Env->LogScriptError("Error: Null or invalid 'this' is used for a method of "
                            "%s class, file %s, line %d\n",
                            classNameArg, srcfileArg, lineArg);
#else
        GUNUSED2(srcfileArg, lineArg);
        Env->LogScriptError("Error: Null or invalid 'this' is used for a method of %s class.\n", classNameArg);
#endif
        return false;
    }
    return true;
}

// FUNCTION: 0x00982E00 GASFnCall::GetLog
