// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include <new>
#include "GASValueProperty.h"
#include "gfx/GFxStringBuiltins.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxFunction.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxASString.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxValue.h"
#include "gfx/GFxArray.h"
#include <ctype.h>

namespace GASValue_Internal
{
void GAS_CheckForListenersMemLeak(GASObject *object);

} // namespace GASValue_Internal
#include <stdlib.h>
#include <string.h>
#include "gfx/GFxStringObject.h"
#include "gfx/GFxBoolean.h"
#include "gfx/GFxLog.h"
#include <stdio.h>

// FUNCTION: 0x0091F990 GASValue::~GASValue

// FUNCTION: 0x0091F9A0 GASValue::SetString
void (GASValue::*SetActionString())(const GASString &)
{
    return &GASValue::SetString;
}

// FUNCTION: 0x0091F9D0 GASValue::SetNumber
void (GASValue::*SetActionNumber())(GASNumber)
{
    return &GASValue::SetNumber;
}

// FUNCTION: 0x0091F9F0 GASValue::SetBool
void (GASValue::*SetActionBoolean())(bool)
{
    return &GASValue::SetBool;
}

// FUNCTION: 0x0092A5A0 GASValue::SetInt
void (GASValue::*SetActionInteger())(int)
{
    return &GASValue::SetInt;
}

// FUNCTION: 0x0092FA20 GASValue::IsFunction
bool (GASValue::*EmitActionValueIsFunction())() const
{
    return &GASValue::IsFunction;
}

// FUNCTION: 0x0092FA40 GASValue::IsNumber
bool (GASValue::*EmitActionValueIsNumber())() const
{
    return &GASValue::IsNumber;
}

// FUNCTION: 0x0092FA60 GASValue::Sub
void (GASValue::*EmitActionValueSub())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Sub;
}

// FUNCTION: 0x0092FAB0 GASValue::Mul
void (GASValue::*EmitActionValueMul())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Mul;
}

// FUNCTION: 0x0092FB00 GASValue::Div
void (GASValue::*EmitActionValueDiv())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Div;
}

// FUNCTION: 0x0092FB50 GASValue::And
void (GASValue::*EmitActionValueAnd())(GASEnvironment *, const GASValue &)
{
    return &GASValue::And;
}

// FUNCTION: 0x0092FB90 GASValue::Or
void (GASValue::*EmitActionValueOr())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Or;
}

// FUNCTION: 0x0092FBD0 GASValue::Xor
void (GASValue::*EmitActionValueXor())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Xor;
}

// FUNCTION: 0x0092FC10 GASValue::Shl
void (GASValue::*EmitActionValueShl())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Shl;
}

// FUNCTION: 0x0092FC50 GASValue::Asr
void (GASValue::*EmitActionValueAsr())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Asr;
}

// FUNCTION: 0x0092FC90 GASValue::Lsr
void (GASValue::*EmitActionValueLsr())(GASEnvironment *, const GASValue &)
{
    return &GASValue::Lsr;
}

// FUNCTION: 0x00982930
static bool StringToNumber(GASNumber *result, const char *text)
{
    char *tail = 0;
    size_t length = gfc_strlen(text);

    if (*text == '0' && tolower(text[1]) == 'x')
    {
        *result = (GASNumber)(SInt32)strtoul(text, &tail, 0);
    }
    else
    {
        if (strcspn(text, ".Ee") != length)
        {
            *result = (GASNumber)strtod(text, &tail);
        }
        else
        {
            size_t digitCount = length;
            const char *digits = text;
            int sign = 1;

            if (*text == '-')
            {
                digits = text + 1;
                sign = -1;
                --digitCount;
            }
            else if (*text == '+')
            {
                digits = text + 1;
                --digitCount;
            }

            if (*digits == '0' && strspn(digits, "01234567") == digitCount)
            {
                *result = (GASNumber)(SInt32)(strtoul(digits, &tail, 8) * sign);
            }
            else
            {
                *result = (GASNumber)(strtod(digits, &tail) * sign);
            }
        }
    }
    if (tail == text || *tail != 0)
    {
        return false;
    }
    return true;
}

// FUNCTION: 0x00982A50
GASValue::GASValue(const GASValue &source)
{
    T.Type = source.T.Type;
    switch (source.T.Type)
    {
    case BOOLEAN:
        V.BooleanValue = source.V.BooleanValue;
        break;
    case STRING:
    case FUNCTION_11:
        V.pStringNode = source.V.pStringNode;
        V.pStringNode->AddRef();
        break;
    case NUMBER:
        NV.NumberValue = source.NV.NumberValue;
        break;
    case INTEGER:
        NV.Int32Value = source.NV.Int32Value;
        break;
    case OBJECT:
        if (source.V.pObjectValue)
        {
            if (source.V.pObjectValue->IsFunction())
            {
                T.Type = FUNCTION;
                V.FunctionValue.Init(source.V.pObjectValue->ToFunction());
            }
            else
            {
                V.pObjectValue = source.V.pObjectValue;
                V.pObjectValue->AddRef();
            }
        }
        else
        {
            V.pObjectValue = 0;
        }
        break;
    case CHARACTER:
        V.pCharHandle = source.V.pCharHandle;
        if (V.pCharHandle)
            V.pCharHandle->AddRef();
        break;
    case FUNCTION:
    case RESOLVEHANDLER:
        V.FunctionValue.Init(source.V.FunctionValue);
        break;
    case PROPERTY:
        V.pProperty = source.V.pProperty;
        V.pProperty->AddRef();
        break;
    }
}

// FUNCTION: 0x00982B90
GASValue::GASValue(GASObject *objArg)
{
    if (objArg && objArg->IsFunction())
    {
        T.Type = FUNCTION;
        V.FunctionValue.Init(objArg->ToFunction());
    }
    else
    {
        T.Type = OBJECT;
        V.pObjectValue = objArg;
        if (V.pObjectValue)
            V.pObjectValue->AddRef();
    }
}

// FUNCTION: 0x00982C00
GASValue::GASValue(GFxASCharacter *characterArg)
{
    T.Type = CHARACTER;

    if (!characterArg)
        V.pCharHandle = 0;
    else if ((V.pCharHandle = characterArg->GetCharacterHandle()) != 0)
        V.pCharHandle->AddRef();
}

// FUNCTION: 0x00982C30
GASValue::GASValue(GASCFunctionPtr funcArg)
{
    T.Type = FUNCTION;
    V.FunctionValue.Init(*new GASCFunctionObject(funcArg));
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

// FUNCTION: 0x00982CD0
GASFunctionRef GASValue::ToResolveHandler() const
{
    if (T.Type == RESOLVEHANDLER)
        return V.FunctionValue;
    return GASFunctionRef();
}

// FUNCTION: 0x00982D00
const GASString &GASValue::GetCharacterNamePath(GASEnvironment *envArg) const
{

    if (V.pCharHandle)
        if (V.pCharHandle->ResolveCharacter(envArg->GetMovieRoot()))
            return V.pCharHandle->GetNamePath();
    return envArg->GetBuiltin(GASBuiltin_empty_);
}

using GASValue_Internal::GAS_CheckForListenersMemLeak;

// A property value: type PROPERTY holding a new GASValueProperty of the getter
// and setter.
// A function stored by name: looked up by the global context.
// FUNCTION: 0x00982D40
GASFunctionRef GASValue::ResolveFunctionName(const GASEnvironment *penv) const
{
    if (penv && IsFunctionName())
    {
        GASString name(penv->GetBuiltin(GASBuiltin_empty_));
        name.AssignNode(V.pStringNode);
        GASFunctionRef function(static_cast<GASFunctionObject *>(penv->GetGC()->ResolveFunctionName(name)));
        return function;
    }
    return GASFunctionRef();
}

// FUNCTION: 0x00982E00 GASFnCall::GetLog

// FUNCTION: 0x00982ED0
GASValue::GASValue(const GASFunctionRef &getter, const GASFunctionRef &setter)
{
    T.Type = PROPERTY;
    V.pProperty = new GASValueProperty(getter, setter);
}

// FUNCTION: 0x00982F20
bool GASValue::ToBool(const GASEnvironment *envArg) const
{
    if (T.Type == STRING)
    {
        if (V.pStringNode->Size == 0)
            return false;

        if (envArg->GetVersion() <= 6)
        {
            GASNumber numVar;
            if (StringToNumber(&numVar, V.pStringNode->pData))
            {
                if (GASNumberUtil::IsNaN(numVar))
                    return false;
                return (!!numVar);
            }
            return false;
        }
        return true;
    }
    else if (T.Type == NUMBER)
    {
        if (GASNumberUtil::IsNaN(NV.NumberValue))
            return false;
        return NV.NumberValue != GFX_ASNUMBER_ZERO;
    }
    else if (T.Type == INTEGER)
    {
        return NV.Int32Value != 0;
    }
    else if (T.Type == BOOLEAN)
    {
        return V.BooleanValue;
    }
    else if (T.Type == OBJECT)
    {
        return V.pObjectValue != NULL;
    }
    else if (T.Type == CHARACTER)
    {
        return ToASCharacter(envArg) != NULL;
    }
    else if (T.Type == FUNCTION)
    {
        return !V.FunctionValue.IsNull();
    }
    else
    {
        GASSERT(T.Type == UNDEFINED || T.Type == NULLTYPE);
        return false;
    }
}

// FUNCTION: 0x00983020
GASFunctionRef GASValue::ToFunction(const GASEnvironment *penv) const
{
    if (T.Type != FUNCTION && T.Type != FUNCTION_11)
        return GASFunctionRef();
    if (T.Type == FUNCTION_11)
        return ResolveFunctionName(penv);
    return V.FunctionValue;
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

// FUNCTION: 0x00983120
GASObject *GASValue::ToObject(const GASEnvironment *penv) const
{
    switch (T.Type)
    {
    case OBJECT:
        return V.pObjectValue;
    case FUNCTION:
        if (V.FunctionValue.GetObjectPtr())
            return V.FunctionValue.GetObjectPtr();
        break;
    case FUNCTION_11: {
        GASObject *pobj;
        {
            GASFunctionRef func = ResolveFunctionName(penv);
            pobj = func.GetObjectPtr();
        }
        if (pobj)
            return pobj;
        break;
    }
    case PROPERTY:
        if (IsProperty())
        {
            GPtr<GFxASCharacter> ptarget = penv->GetTarget();
            if (ptarget)
            {
                GASValue val;
                if (GetPropertyValue(const_cast<GASEnvironment *>(penv), ptarget.GetPtr(), &val))
                    return val.ToObject(penv);
            }
        }
        break;
    }
    return NULL;
}

// FUNCTION: 0x00983240
GASObjectInterface *GASValue::ToObjectInterface(const GASEnvironment *environment) const
{
    if (T.Type == CHARACTER)
        return ToASCharacter(environment);
    return ToObject(environment);
}

namespace GASValue_Internal
{
// FUNCTION: 0x00983280
void GAS_CheckForListenersMemLeak(GASObject *objectValueArg)
{
    if (objectValueArg->RefCount == 2 && objectValueArg->IsListenerSet)
    {
        GASMember valVar;

        GASString::RawCompareKey rkeyVar("_listeners", sizeof("_listeners") - 1);

        if (objectValueArg->Members.get_alt(rkeyVar, &valVar))
        {
            GASObject *vobjVar = valVar.Value.ToObject();
            if (vobjVar && vobjVar->GetObjectType() == GASObject::Object_Array)
            {
                GASArrayObject *arrayObjVar = static_cast<GASArrayObject *>(vobjVar);
                for (int iVar = 0, nVar = arrayObjVar->GetSize(); iVar < nVar; ++iVar)
                {
                    GASValue *elemVar = arrayObjVar->GetElementPtr(iVar);
                    if (elemVar && elemVar->IsObject())
                    {
                        if (elemVar->ToObject() == objectValueArg)
                        {
                            elemVar->V.pObjectValue->Release();
                            elemVar->V.pObjectValue = 0;
                            break;
                        }
                    }
                }
            }
        }
    }
}

} // namespace GASValue_Internal
// FUNCTION: 0x00983360
void GASValue::DropRefs()
{
    switch (T.Type)
    {
    case STRING:
    case FUNCTION_11:

        V.pStringNode->Release();
        break;

    case FUNCTION:
    case RESOLVEHANDLER:
        if (V.FunctionValue != NULL)
        {
            V.FunctionValue.DropRefs();
        }
        break;

    case OBJECT:
        if (V.pObjectValue)
        {

            GAS_CheckForListenersMemLeak(V.pObjectValue);
            V.pObjectValue->Release();
            V.pObjectValue = 0;
        }
        break;

    case CHARACTER:
        if (V.pCharHandle)
        {
            V.pCharHandle->Release();
            V.pCharHandle = 0;
        }
        break;

    case PROPERTY:
        if (V.pProperty)
        {
            V.pProperty->Release();
            V.pProperty = 0;
        }
        break;
    }
}

// FUNCTION: 0x00983430
GASValue &GASFnCall::Arg(int nArg) const
{
    GASSERT(nArg < NArgs);
    return Env->Bottom(FirstArgBottomIndex - nArg);
}

// FUNCTION: 0x00983480
void GASValue::operator=(const GASValue &vArg)
{

    if (T.Type >= STRING)
        DropRefs();

    T.Type = vArg.T.Type;

    switch (vArg.T.Type)
    {
    case BOOLEAN:
        V.BooleanValue = vArg.V.BooleanValue;
        break;

    case STRING:
    case FUNCTION_11:
        V.pStringNode = vArg.V.pStringNode;
        V.pStringNode->AddRef();
        break;

    case NUMBER:
        NV.NumberValue = vArg.NV.NumberValue;
        break;

    case INTEGER:
        NV.Int32Value = vArg.NV.Int32Value;
        break;

    case OBJECT:
        if (vArg.V.pObjectValue)
        {
            if (vArg.V.pObjectValue->IsFunction())
            {
                T.Type = FUNCTION;
                V.FunctionValue.Init(vArg.V.pObjectValue->ToFunction());
            }
            else
            {
                V.pObjectValue = vArg.V.pObjectValue;
                V.pObjectValue->AddRef();
            }
        }
        else
        {
            V.pObjectValue = 0;
        }
        break;

    case CHARACTER:
        V.pCharHandle = vArg.V.pCharHandle;
        if (V.pCharHandle)
            V.pCharHandle->AddRef();
        break;

    case FUNCTION:
    case RESOLVEHANDLER:
        V.FunctionValue.Init(vArg.V.FunctionValue);
        break;

    case PROPERTY:
        V.pProperty = vArg.V.pProperty;
        V.pProperty->AddRef();
        break;
    }
}

// Converts a GASValue into its ActionScript GASString representation.
// FUNCTION: 0x009835B0
GASString GASValue::ToStringImpl(GASEnvironment *envArg, int precisionArg, bool debugArg) const
{
    GASSERT(envArg);
    GASString stringValVar(envArg->GetBuiltin(GASBuiltin_empty_));

    switch (T.Type)
    {
    case STRING:
        stringValVar.AssignNode(V.pStringNode);
        break;

    case NUMBER: {
        GFxString stringValueVar;
        GASNumberUtil::ToString(NV.NumberValue, stringValueVar, (precisionArg < 0) ? 10 : -precisionArg);
        stringValVar = envArg->CreateString(stringValueVar);
    }
    break;

    case INTEGER: {
        GFxString stringValueVar;
        GASNumberUtil::IntToString(NV.Int32Value, stringValueVar, (precisionArg < 0) ? 10 : -precisionArg);
        stringValVar = envArg->CreateString(stringValueVar);
    }
    break;

    case UNDEFINED:
        stringValVar = envArg->GetBuiltin(GASBuiltin_undefined);
        break;

    case NULLTYPE:
        stringValVar = envArg->GetBuiltin(GASBuiltin_null);
        break;

    case BOOLEAN:
        stringValVar = envArg->GetBuiltin(V.BooleanValue ? GASBuiltin_true : GASBuiltin_false);
        break;

    case OBJECT:
    case CHARACTER: {
        GASValue toStringFuncVar;
        GASObjectInterface *iobjVar = ToObjectInterface(envArg);

        if (!debugArg && iobjVar &&
            iobjVar->GetMemberRaw(envArg->GetSC(), envArg->GetBuiltin(GASBuiltin_toString), &toStringFuncVar))
        {
            if (envArg->RecursionGuardStart(GASEnvironment::RG_ToString, iobjVar, 1))
            {
                GASValue resultVar;
                GAS_Invoke(toStringFuncVar, &resultVar, iobjVar, envArg, 0, 0, 0);
                stringValVar = resultVar.ToString(envArg);
                envArg->RecursionGuardEnd(GASEnvironment::RG_ToString, iobjVar);
            }
            else
            {
                stringValVar = envArg->GetBuiltin(GASBuiltin_typeObject_);
            }
        }
        else
        {
            const char *textVar;

            if ((T.Type == OBJECT) && V.pObjectValue && (textVar = V.pObjectValue->GetTextValue(envArg)) != 0)
            {
                stringValVar = envArg->CreateString(textVar);
            }
            else if ((T.Type == CHARACTER) && V.pCharHandle)
            {
                stringValVar = GetCharacterNamePath(envArg);
            }
            else
            {
                stringValVar = envArg->GetBuiltin(GASBuiltin_objectObject_);
            }
        }
    }
    break;

    case FUNCTION:
    case FUNCTION_11:
        stringValVar = envArg->GetBuiltin(GASBuiltin_typeFunction_);
        break;

    case PROPERTY:
        stringValVar = envArg->CreateConstString("[property]");
        break;

    case RESOLVEHANDLER:
        stringValVar = envArg->CreateConstString("[resolveHandler]");
        break;

    default:
        stringValVar = envArg->GetBuiltin(GASBuiltin_badtype_);
        GASSERT(0);
        break;
    }

    return stringValVar;
}

// FUNCTION: 0x00983980
GASString GASValue::ToString(GASEnvironment *envArg, int recisionArg) const
{
    return ToStringImpl(envArg, recisionArg, 0);
}

// FUNCTION: 0x009839A0
GASString GASValue::ToDebugString(GASEnvironment *envArg) const
{
    return ToStringImpl(envArg, -1, 1);
}

// FUNCTION: 0x009839C0
GASString GASValue::ToStringVersioned(GASEnvironment *envArg, UInt versionArg) const
{
    if (GetType() == UNDEFINED)
    {

        if (versionArg > 0 && versionArg <= 6)
        {
            return envArg->GetBuiltin(GASBuiltin_empty_);
        }
        else
        {
            return envArg->GetBuiltin(GASBuiltin_undefined);
        }
    }

    return ToStringImpl(envArg, -1, 0);
}

// FUNCTION: 0x00983A20
GASNumber GASValue::ToNumber(GASEnvironment *environment) const
{
    if (T.Type == NUMBER)
    {
        return NV.NumberValue;
    }
    else if (T.Type == INTEGER)
    {
        return (GASNumber)NV.Int32Value;
    }
    else if (T.Type == STRING)
    {
        GASNumber number;
        if (!StringToNumber(&number, V.pStringNode->pData))
        {
            number = GASNumberUtil::NaN();
        }
        return number;
    }
    else if (T.Type == NULLTYPE)
    {
        UInt version = environment->GetVersion();
        if (version <= 6)
            return GFX_ASNUMBER_ZERO;
        else
            return GASNumberUtil::NaN();
    }
    else if (T.Type == BOOLEAN)
    {
        return V.BooleanValue ? (GASNumber)1 : (GASNumber)0;
    }
    else if (T.Type == CHARACTER)
    {
        return GASNumberUtil::NaN();
    }
    else if ((T.Type == OBJECT && V.pObjectValue) || T.Type == FUNCTION)
    {
        GASValue valueOf;
        GASObjectInterface *object = ToObjectInterface(environment);

        if (environment &&
            object->GetMemberRaw(environment->GetSC(), environment->GetBuiltin(GASBuiltin_valueOf), &valueOf))
        {
            GASNumber number;
            if (environment->RecursionGuardStart(GASEnvironment::RG_ValueOf, object, 1))
            {
                GASValue result;
                GAS_Invoke(valueOf, &result, object, environment, 0, 0, 0);
                number = result.ToNumber(environment);
                environment->RecursionGuardEnd(GASEnvironment::RG_ValueOf, object);
            }
            else
                number = GASNumberUtil::NaN();
            return number;
        }
        else
        {
            if (T.Type == CHARACTER)
                return GASNumberUtil::NaN();

            const char *text = object->GetTextValue(environment);
            if (text)
            {
                return (GASNumber)atof(text);
            }
        }
        return GFX_ASNUMBER_ZERO;
    }
    else if (T.Type == UNDEFINED)
    {
        UInt version = environment->GetVersion();

        if (version > 0 && version <= 6)
            return GFX_ASNUMBER_ZERO;
        else
            return GASNumberUtil::NaN();
    }
    else
    {
        return GFX_ASNUMBER_ZERO;
    }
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

// FUNCTION: 0x00983DF0
void GASValue::ConvertToNumber(GASEnvironment *pEnvArg)
{
    SetNumber(ToNumber(pEnvArg));
}

// FUNCTION: 0x00983E30
void GASValue::ConvertToStringVersioned(GASEnvironment *pEnvArg, UInt versionArg)
{
    GASString strVar = ToStringVersioned(pEnvArg, versionArg);
    DropRefs();
    T.Type = STRING;
    V.pStringNode = strVar.GetNode();
    V.pStringNode->AddRef();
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

// FUNCTION: 0x00983F10
void GASValue::SetAsResolveHandler(const GASFunctionRefBase &function)
{
    DropRefs();
    T.Type = RESOLVEHANDLER;
    V.FunctionValue.Init(function, 0);
}

// FUNCTION: 0x00983F30
void GASValue::StringConcat(GASEnvironment *envArg, const GASString &strArg)
{
    GASString tempstrVar(ToString(envArg) + strArg);
    DropRefs();
    T.Type = STRING;
    V.pStringNode = tempstrVar.GetNode();
    V.pStringNode->AddRef();
}

// FUNCTION: 0x00983FA0
GASValue GASValue::ToPrimitive(GASEnvironment *penv, Hint hint) const
{
    GUNUSED(hint);
    if (T.Type != OBJECT && T.Type != CHARACTER && T.Type != FUNCTION)
        return *this;
    GASValue method;
    GASObjectInterface *pobj = ToObjectInterface(penv);
    if (penv && pobj && pobj->GetMemberRaw(penv->GetSC(), penv->GetBuiltin(GASBuiltin_valueOf), &method))
    {
        GASValue result;
        GAS_Invoke(method, &result, pobj, penv, 0, 0, NULL);
        return result;
    }
    else
    {
        GASValue result;
        const char *ptext;
        if (T.Type == CHARACTER && V.pCharHandle)
            result.SetString(GetCharacterNamePath(penv));
        else if (T.Type == OBJECT && V.pObjectValue && (ptext = V.pObjectValue->GetTextValue(penv)) != 0)
            result.SetString(penv->CreateString(ptext));
        else
            result.SetString(ToString(penv));
        return result;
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

// FUNCTION: 0x00984200
void GASValue::SetAsObject(GASObject *objArg)
{
    if (objArg && objArg->IsFunction())
    {
        SetAsFunction(objArg->ToFunction());
    }
    else if (T.Type != OBJECT || V.pObjectValue != objArg)
    {
        DropRefs();
        T.Type = OBJECT;
        V.pObjectValue = objArg;
        if (V.pObjectValue)
            V.pObjectValue->AddRef();
    }
}

void GASValue::ConvertToString(GASEnvironment *pEnvArg)
{
    GASString strVar = ToString(pEnvArg);
    DropRefs();
    T.Type = STRING;
    V.pStringNode = strVar.GetNode();
    V.pStringNode->AddRef();
}

// FUNCTION: 0x00984280
void GASValue::SetAsObjectInterface(GASObjectInterface *objArg)
{

    if (objArg->IsASCharacter())
        SetAsCharacter((GFxASCharacter *)objArg);
    else
        SetAsObject((GASObject *)objArg);
}

// FUNCTION: 0x009842C0
void GASValue::Add(GASEnvironment *envArg, const GASValue &vArg)
{
    GASValue v1Var, v2Var;

    v1Var = ToPrimitive(envArg);
    v2Var = vArg.ToPrimitive(envArg);

    if (v1Var.T.Type == STRING || v2Var.T.Type == STRING)
    {
        UInt versionVar = envArg->GetVersion();

        v1Var.ConvertToStringVersioned(envArg, versionVar);
        v1Var.StringConcat(envArg, v2Var.ToStringVersioned(envArg, versionVar));
        SetString(v1Var.ToString(envArg));
    }
    else
    {
        SetNumber(v1Var.ToNumber(envArg) + v2Var.ToNumber(envArg));
    }
}

// FUNCTION: 0x00984420
bool GASValue::IsEqual(GASEnvironment *envArg, const GASValue &vArg) const
{
    bool thisNullTypeVar = (T.Type == UNDEFINED) || (T.Type == NULLTYPE);
    bool vNullTypeVar = (vArg.GetType() == UNDEFINED) || (vArg.GetType() == NULLTYPE);

    if (thisNullTypeVar || vNullTypeVar)
    {
        return thisNullTypeVar == vNullTypeVar;
    }

    switch (T.Type)
    {
    case STRING:
        if (vArg.IsNumber())

            return GASValue(ToNumber(envArg)).IsEqual(envArg, vArg);
        else if (vArg.T.Type == BOOLEAN)

            return IsEqual(envArg, GASValue(vArg.ToNumber(envArg)));
        else if (vArg.IsFunction() || vArg.IsObject())
        {

            GASValue rimValVar = vArg.ToPrimitive(envArg);
            if (rimValVar.IsPrimitive())
                return IsEqual(envArg, rimValVar);
            else
                return false;
        }
        return GASString(V.pStringNode) == vArg.ToString(envArg);

    case NUMBER: {
        GASNumber pvVar;
        if (vArg.T.Type == BOOLEAN)

            pvVar = vArg.ToNumber(envArg);
        else if (vArg.IsFunction() || vArg.IsObject())
        {

            GASValue rimValVar = vArg.ToPrimitive(envArg);
            if (rimValVar.IsPrimitive())
                return IsEqual(envArg, rimValVar);
            else
                return false;
        }
        else
            pvVar = vArg.ToNumber(envArg);

        if (GASNumberUtil::IsNaN(NV.NumberValue) && GASNumberUtil::IsNaN(pvVar))
            return true;
        else if (GASNumberUtil::IsNaN(NV.NumberValue) || GASNumberUtil::IsNaN(pvVar))
            return false;
        return NV.NumberValue == pvVar;
    }
    case INTEGER: {
        if (vArg.T.Type == NUMBER)
        {

            GASValue dvVar;
            dvVar.SetNumber((GASNumber)NV.Int32Value);
            return dvVar.IsEqual(envArg, vArg);
        }
        SInt32 pvVar;
        if (vArg.T.Type == BOOLEAN)

            pvVar = vArg.ToInt32(envArg);
        else if (vArg.IsFunction() || vArg.IsObject())
        {

            GASValue rimValVar = vArg.ToPrimitive(envArg);
            if (rimValVar.IsPrimitive())
                return IsEqual(envArg, rimValVar);
            else
                return false;
        }
        else
            pvVar = vArg.ToInt32(envArg);

        return NV.Int32Value == pvVar;
    }
    case BOOLEAN:

        return GASValue(ToNumber(envArg)).IsEqual(envArg, vArg);

    case OBJECT:
    case FUNCTION:
        if (vArg.IsNumber() || vArg.T.Type == STRING || vArg.T.Type == BOOLEAN)
        {

            GASValue rimValVar = ToPrimitive(envArg);
            if (rimValVar.IsPrimitive())
                return rimValVar.IsEqual(envArg, vArg);
            else
                return false;
        }
        if (T.Type == OBJECT && vArg.T.Type == OBJECT)
            return V.pObjectValue == vArg.V.pObjectValue;
        else if (T.Type == FUNCTION && vArg.T.Type == FUNCTION)
            return V.FunctionValue == vArg.V.FunctionValue;
        return false;

    case CHARACTER:
        if (vArg.T.Type != CHARACTER)
            return false;
        if (!V.pCharHandle || !vArg.V.pCharHandle)
            return V.pCharHandle == vArg.V.pCharHandle;
        return GetCharacterNamePath(envArg) == vArg.GetCharacterNamePath(envArg);

    default:
        break;
    }

    return T.Type == vArg.T.Type;
}

// FUNCTION: 0x00984930
GASValue GASValue::Compare(GASEnvironment *envArg, const GASValue &vArg, int actionArg) const
{
    if (actionArg == 0)
        return GASValue(IsEqual(envArg, vArg));

    GASValue v1Var = ToPrimitive(envArg);
    GASValue v2Var = vArg.ToPrimitive(envArg);
    bool resultVar = false;
    if (v1Var.IsString() && v2Var.IsString())
    {

        if (actionArg < 0)
            return (v1Var.ToString(envArg) < v2Var.ToString(envArg));
        else
            return (v1Var.ToString(envArg) > v2Var.ToString(envArg));
    }
    if (envArg->GetVersion() > 6 && (v1Var.IsUndefined() || v2Var.IsUndefined()))
        return GASValue();

    GASNumber val1Var, val2Var;
    if (actionArg < 0)
    {
        val1Var = v1Var.ToNumber(envArg);
        val2Var = v2Var.ToNumber(envArg);
    }
    else
    {
        val2Var = v1Var.ToNumber(envArg);
        val1Var = v2Var.ToNumber(envArg);
    }

    if (GASNumberUtil::IsNaN(val1Var) || GASNumberUtil::IsNaN(val2Var))
        return GASValue();
    if (val1Var == val2Var)
        resultVar = false;
    else if (GASNumberUtil::IsNEGATIVE_ZERO(val1Var) && GASNumberUtil::IsPOSITIVE_ZERO(val2Var))
        resultVar = false;
    else if (GASNumberUtil::IsNEGATIVE_ZERO(val2Var) && GASNumberUtil::IsPOSITIVE_ZERO(val1Var))
        resultVar = false;
    else if (GASNumberUtil::IsPOSITIVE_INFINITY(val1Var))
        resultVar = false;
    else if (GASNumberUtil::IsPOSITIVE_INFINITY(val2Var))
        resultVar = true;
    else if (GASNumberUtil::IsNEGATIVE_INFINITY(val2Var))
        resultVar = false;
    else if (GASNumberUtil::IsNEGATIVE_INFINITY(val1Var))
        resultVar = true;
    else
        resultVar = (val1Var < val2Var);
    return GASValue(resultVar);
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

// FUNCTION: 0x00984C40
void GASValue::SetPropertyValue(GASEnvironment *env, GASObjectInterface *object, const GASValue &value)
{
    if (IsProperty())
    {
        if (env)
        {
            if (!V.pProperty->SetterMethod.IsNull())
            {
                GASValue result;
                env->Push(value);
                V.pProperty->SetterMethod.Invoke(GASFnCall(&result, object, env, 1, env->GetTopIndex()));
                env->Drop1();
            }
            else if (env->IsVerboseActionErrors())
                env->LogScriptError("Error: setter method is null.");
        }
    }
}
