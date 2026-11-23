// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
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

// FUNCTION: 0x00982930
static bool StringToNumber(GASNumber* resultArg, const char* strArg)
{
    char* tailVar = 0;
    size_t lenVar = gfc_strlen (strArg);

    if (*strArg == '0' && tolower (*(strArg+1)) == 'x')
    {

        *resultArg = (GASNumber)(SInt32)strtoul(strArg, &tailVar, 0);
    }
    else
    {

        if (strcspn (strArg, ".Ee") != lenVar)
        {
            *resultArg = (GASNumber)strtod(strArg, &tailVar);
        }
        else
        {
            size_t lenPtrVar = lenVar;
            const char* ositiveVar = strArg;
            int signVar = 1;

            if (*strArg == '-')
            {
                ositiveVar = strArg + 1;
                signVar = -1;
                --lenPtrVar;
            }
            else if (*strArg == '+')
            {
                ositiveVar = strArg + 1;
                --lenPtrVar;
            }

            if (*ositiveVar == '0' && strspn (ositiveVar, "01234567") == lenPtrVar)
            {
                *resultArg = (GASNumber)(SInt32)(strtoul(ositiveVar, &tailVar, 8) * signVar);
            }
            else
            {
                *resultArg = (GASNumber)(strtod (ositiveVar, &tailVar) * signVar);
            }
        }
    }
    if (tailVar == strArg || *tailVar != 0)
    {

        return false;
    }
    return true;
}

GASValueProperty::GASValueProperty
(const GASFunctionRef& getterMethodArg, const GASFunctionRef& setterMethodArg) :
GetterMethod(getterMethodArg), SetterMethod(setterMethodArg)
{
}

GASValue::GASValue(const GASValue& vArg)
{
    T.Type = vArg.T.Type;

    switch(vArg.T.Type)
    {
        case BOOLEAN:
        V.BooleanValue = vArg.V.BooleanValue;
        break;

        case STRING:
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
        V.FunctionValue.Init(vArg.V.FunctionValue);
        break;

        case PROPERTY:
        V.pProperty = vArg.V.pProperty;
        V.pProperty->AddRef();
        break;
    }
}

void GASValue::operator = (const GASValue& vArg)
{

    if (T.Type >= STRING)
    DropRefs();

    T.Type = vArg.T.Type;

    switch(vArg.T.Type)
    {
        case BOOLEAN:
        V.BooleanValue = vArg.V.BooleanValue;
        break;

        case STRING:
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
        V.FunctionValue.Init(vArg.V.FunctionValue);
        break;

        case PROPERTY:
        V.pProperty = vArg.V.pProperty;
        V.pProperty->AddRef();
        break;
    }
}

GASValue::GASValue(GASObject* objArg)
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
GASValue::GASValue(GFxASCharacter* characterArg)
{
    T.Type = CHARACTER;

    if (!characterArg)
    V.pCharHandle = 0;
    else if ((V.pCharHandle = characterArg->GetCharacterHandle())!=0)
    V.pCharHandle->AddRef();
}

GASValue::GASValue(GASCFunctionPtr funcArg)
{
    T.Type = FUNCTION;
    V.FunctionValue.Init(*new GASFunctionObject (funcArg));
}

// FUNCTION: 0x00982C80
GASValue::GASValue(const GASFunctionRef& funcArg)
{
    T.Type = FUNCTION;
    V.FunctionValue.Init(funcArg);
}

GASValue::GASValue(const GASFunctionRef& getterArg, const GASFunctionRef& setterArg)
{
    T.Type = PROPERTY;
    V.pProperty = new GASValueProperty(getterArg, setterArg);
}

GASString GASValue::ToStringImpl(GASEnvironment* envArg, int recisionArg, bool debugArg) const
{
    GASSERT(envArg);
    GASString stringValVar(envArg->GetBuiltin(GASBuiltin_empty_));

    if (T.Type == STRING)
    {

        stringValVar.AssignNode(V.pStringNode);
    }

    else if (T.Type == NUMBER)
    {
        GFxString stringValueVar;
        GASNumberUtil::ToString(NV.NumberValue, stringValueVar, (recisionArg < 0) ? 10 : -recisionArg);
        stringValVar = envArg->CreateString(stringValueVar);

    }
    else if (T.Type == INTEGER)
    {
        GFxString stringValueVar;
        GASNumberUtil::IntToString(NV.Int32Value, stringValueVar, (recisionArg < 0) ? 10 : -recisionArg);
        stringValVar = envArg->CreateString(stringValueVar);

    }
    else if (T.Type == UNDEFINED)
    {

        stringValVar = envArg->GetBuiltin(GASBuiltin_undefined);
    }
    else if (T.Type == NULLTYPE)
    {
        stringValVar = envArg->GetBuiltin(GASBuiltin_null);
    }
    else if (T.Type == BOOLEAN)
    {
        stringValVar = envArg->GetBuiltin(V.BooleanValue ? GASBuiltin_true : GASBuiltin_false);
    }
    else if ((T.Type == OBJECT) || (T.Type == CHARACTER))
    {

        GASValue toStringFuncVar;
        GASObjectInterface * iobjVar = ToObjectInterface(envArg);

        if (!debugArg && iobjVar &&
        iobjVar->GetMemberRaw(envArg->GetSC(),
        envArg->GetBuiltin(GASBuiltin_toString), &toStringFuncVar))
        {

            if (envArg->RecursionGuardStart(GASEnvironment::RG_ToString, iobjVar, 1))
            {
                GASValue resultVar;
                GAS_Invoke(toStringFuncVar, &resultVar, iobjVar, envArg, 0, 0);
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

            const char* textVar;

            if ((T.Type == OBJECT) && V.pObjectValue &&
            (textVar = V.pObjectValue->GetTextValue(envArg))!=0)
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
    else if (T.Type == FUNCTION)
    {

        stringValVar = envArg->GetBuiltin(GASBuiltin_typeFunction_);
    }
    else if (T.Type == PROPERTY)
    {

        stringValVar = envArg->CreateConstString("[property]");
    }
    else
    {
        stringValVar = envArg->GetBuiltin(GASBuiltin_badtype_);
        GASSERT(0);
    }

    return stringValVar;
}

GASString GASValue::ToString(GASEnvironment* envArg, int recisionArg) const
{
    return ToStringImpl(envArg, recisionArg, 0);
}
GASString GASValue::ToDebugString(GASEnvironment* envArg) const
{
    return ToStringImpl(envArg, -1, 1);
}

GASString GASValue::ToStringVersioned(GASEnvironment* envArg, UInt versionArg) const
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

GASNumber GASValue::ToNumber(GASEnvironment* envArg) const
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

        GASNumber numVar;
        if (!StringToNumber(&numVar, V.pStringNode->pData))
        {

            numVar = GASNumberUtil::NaN();
        }
        return numVar;
    }
    else if (T.Type == NULLTYPE)
    {
        UInt versionVar = envArg->GetVersion();
        if (versionVar <= 6)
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
    else if ( ((T.Type == OBJECT) && V.pObjectValue) ||
    (T.Type == FUNCTION))
    {

        GASValue toValueFuncVar;
        GASObjectInterface * iobjVar = ToObjectInterface(envArg);

        if (envArg && iobjVar->GetMemberRaw(envArg->GetSC(), envArg->GetBuiltin(GASBuiltin_valueOf), &toValueFuncVar))
        {

            GASNumber retValVar;
            if (envArg->RecursionGuardStart(GASEnvironment::RG_ValueOf, iobjVar, 1))
            {
                GASValue resultVar;
                GAS_Invoke(toValueFuncVar, &resultVar, iobjVar, envArg, 0, 0);
                retValVar = resultVar.ToNumber(envArg);
                envArg->RecursionGuardEnd(GASEnvironment::RG_ValueOf, iobjVar);
            }
            else
            retValVar = GASNumberUtil::NaN();
            return retValVar;
        }
        else
        {

            if (T.Type == CHARACTER)
            return GASNumberUtil::NaN();

            const char* textvalVar = iobjVar->GetTextValue(envArg);
            if (textvalVar)
            {
                return (GASNumber)atof(textvalVar);
            }
        }
        return GFX_ASNUMBER_ZERO;
    }
    else if (T.Type == UNDEFINED)
    {
        UInt versionVar = envArg->GetVersion();

        if (versionVar > 0 && versionVar <= 6)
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
SInt32 GASValue::ToInt32(GASEnvironment* envArg) const
{
    if (T.Type == INTEGER)
    {
        return NV.Int32Value;
    }
    else
    {

        static const GASNumber UINT32MAX = GASNumber(~0u);
        static const GASNumber INT32MAX = GASNumber(1UL<<31)-1;
        static const GASNumber INT32MIN = -GASNumber(1UL<<31);

        GASNumber vVar = ToNumber(envArg);
        if (vVar == 0 || GASNumberUtil::IsNaNOrInfinity(vVar))
        return 0;
        if (vVar >= INT32MIN && vVar <= INT32MAX)
        return (SInt32)vVar;

        GASNumber anvVar = floor(GTL::gabs(vVar));
        UInt32 uvVar = (UInt32)fmod(anvVar, UINT32MAX + 1);

        SInt32 rvVar = -SInt32(~0u - uvVar + 1);
        if (vVar < 0) rvVar = -rvVar;

        return rvVar;
    }
}

// FUNCTION: 0x00983CF0
UInt32 GASValue::ToUInt32(GASEnvironment* envArg) const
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
        if (vVar < 0) uvVar = 0u-uvVar;
        return uvVar;
    }
}

// FUNCTION: 0x00982F20
bool GASValue::ToBool(const GASEnvironment* envArg) const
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
                if (GASNumberUtil::IsNaN(numVar)) return false;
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
        return !V.FunctionValue.IsNull ();
    }
    else
    {
        GASSERT(T.Type == UNDEFINED || T.Type == NULLTYPE);
        return false;
    }
}

GASObject* GASValue::ToObject(const GASEnvironment* envArg) const
{
    if (T.Type == OBJECT)
    {

        return V.pObjectValue;
    }
    else if (T.Type == FUNCTION && !V.FunctionValue.IsNull ())
    {
        return V.FunctionValue.GetObjectPtr();
    }
    else if (T.Type == CHARACTER)
    {

        GFC_DEBUG_WARNING(1, "GASValue::ToObject() invoked on a character. Need to use ToObjectInterface?");
    }
    else if (T.Type == PROPERTY && envArg)
    {
        if (IsProperty())
        {
            GPtr<GFxASCharacter> ascharVar = envArg->GetTarget();
            if (ascharVar)
            {
                GASValue valVar;

                if (GetPropertyValue(const_cast<GASEnvironment*>(envArg), ascharVar.GetPtr(), &valVar))
                return valVar.ToObject(envArg);
            }
        }
    }
    return NULL;
}

// FUNCTION: 0x00982CA0
GFxASCharacter* GASValue::ToASCharacter(const GASEnvironment* envArg) const
{
    if (T.Type == CHARACTER && envArg)
    {
        if (V.pCharHandle)
        return V.pCharHandle->ResolveCharacter(envArg->GetMovieRoot());
    }
    return 0;
}

GASObjectInterface* GASValue::ToObjectInterface(const GASEnvironment* envArg) const
{
    if (T.Type == CHARACTER)
    return ToASCharacter(envArg);
    return ToObject(envArg);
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
void GASValue::ConvertToNumber(GASEnvironment* pEnvArg)
{
    SetNumber(ToNumber(pEnvArg));
}

void GASValue::ConvertToString(GASEnvironment* pEnvArg)
{
    GASString strVar = ToString(pEnvArg);
    DropRefs();
    T.Type = STRING;
    V.pStringNode = strVar.GetNode();
    V.pStringNode->AddRef();
}

void GASValue::ConvertToStringVersioned(GASEnvironment* pEnvArg, UInt versionArg)
{
    GASString strVar = ToStringVersioned(pEnvArg, versionArg);
    DropRefs();
    T.Type = STRING;
    V.pStringNode = strVar.GetNode();
    V.pStringNode->AddRef();
}

void GASValue::SetAsObject(GASObject* objArg)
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

// FUNCTION: 0x00983E70
void GASValue::SetAsCharacterHandle(GFxCharacterHandle* charArg)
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
void GASValue::SetAsCharacter(GFxASCharacter* charArg)
{
    SetAsCharacterHandle(charArg ? charArg->GetCharacterHandle() : 0);
}

void GASValue::SetAsObjectInterface(GASObjectInterface* objArg)
{

    if (objArg->IsASCharacter())
    SetAsCharacter((GFxASCharacter*) objArg);
    else
    SetAsObject((GASObject*) objArg);
}

// FUNCTION: 0x00983ED0
void GASValue::SetAsFunction(const GASFunctionRefBase& funcArg)
{
    if (T.Type != FUNCTION || V.FunctionValue != funcArg)
    {
        DropRefs();
        T.Type = FUNCTION;
        V.FunctionValue.Init(funcArg);
    }
}

void GASValue::Add(GASEnvironment* envArg, const GASValue& vArg)
{
    GASValue v1Var, v2Var;

    v1Var = ToPrimitive (envArg);
    v2Var = vArg.ToPrimitive (envArg);

    if(v1Var.T.Type == STRING || v2Var.T.Type == STRING)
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

bool GASValue::IsEqual (GASEnvironment* envArg, const GASValue& vArg) const
{
    bool thisNullTypeVar = (T.Type == UNDEFINED) || (T.Type == NULLTYPE);
    bool vNullTypeVar = (vArg.GetType() == UNDEFINED) || (vArg.GetType() == NULLTYPE);

    if (thisNullTypeVar || vNullTypeVar)
    {
        return thisNullTypeVar == vNullTypeVar;
    }

    switch(T.Type)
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

        case NUMBER:
        {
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
        case INTEGER:
        {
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

GASValue GASValue::Compare (GASEnvironment* envArg, const GASValue& vArg, int actionArg) const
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

void GASValue::StringConcat(GASEnvironment* envArg, const GASString& strArg)
{
    GASString tempstrVar(ToString(envArg) + strArg);
    DropRefs();
    T.Type = STRING;
    V.pStringNode = tempstrVar.GetNode();
    V.pStringNode->AddRef();
}

static void GAS_CheckForListenersMemLeak(GASObject* objectValueArg)
{
    if (objectValueArg->RefCount == 2 && objectValueArg->IsListenerSet)
    {
        GASMember valVar;

        GASString::RawCompareKey rkeyVar("_listeners", sizeof("_listeners")-1);

        if (objectValueArg->Members.get_alt(rkeyVar, &valVar))
        {
            GASObject* vobjVar = valVar.Value.ToObject();
            if (vobjVar && vobjVar->GetObjectType() == GASObject::Object_Array)
            {
                GASArrayObject* arrayObjVar = static_cast<GASArrayObject*>(vobjVar);
                for(int iVar = 0, nVar = arrayObjVar->GetSize(); iVar < nVar; ++iVar)
                {
                    GASValue* elemVar = arrayObjVar->GetElementPtr(iVar);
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

void GASValue::DropRefs()
{
    switch(T.Type)
    {
        case STRING:

        V.pStringNode->Release();
        break;

        case FUNCTION:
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

GASValue GASValue::ToPrimitive(GASEnvironment* envArg, GASValue::Hint ) const
{
    if ((T.Type == OBJECT) || (T.Type == CHARACTER) || (T.Type == FUNCTION))
    {
        GASValue toValueFuncVar;
        GASObjectInterface * iobjVar = ToObjectInterface(envArg);

        if (envArg && iobjVar && iobjVar->GetMemberRaw(envArg->GetSC(), envArg->GetBuiltin(GASBuiltin_valueOf), &toValueFuncVar))
        {
            GASValue resultVar;
            GAS_Invoke(toValueFuncVar, &resultVar, iobjVar, envArg, 0, 0);
            return resultVar;
        }
        else
        {
            GASValue retVar;
            const char* strVar;

            if ((T.Type == CHARACTER) && V.pCharHandle)
            {
                retVar.SetString(GetCharacterNamePath(envArg));
            }
            else if ((T.Type == OBJECT) && V.pObjectValue &&
            (strVar = V.pObjectValue->GetTextValue(envArg))!=0)
            {
                retVar.SetString(envArg->CreateString(strVar));
            }
            else
            {
                retVar.SetString(ToString(envArg));

            }
            return retVar;

        }
    }

    return *this;
}

bool GASValue::GetPropertyValue(GASEnvironment* envArg, GASObjectInterface* thisArg, GASValue* valueArg) const
{
    if (IsProperty() && envArg)
    {
        if (!V.pProperty->GetterMethod.IsNull())
        {
            GASValue resultVar;
            V.pProperty->GetterMethod(GASFnCall(&resultVar, thisArg, envArg, 0, 0));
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

void GASValue::SetPropertyValue(GASEnvironment* envArg, GASObjectInterface* thisArg, const GASValue& valArg)
{
    if (IsProperty() && envArg)
    {
        if (!V.pProperty->SetterMethod.IsNull())
        {
            GASValue resultVar;
            envArg->Push(valArg);
            V.pProperty->SetterMethod(GASFnCall(&resultVar, thisArg, envArg, 1, envArg->GetTopIndex()));
            envArg->Drop(1);

        }
        else
        {
            if (envArg->IsVerboseActionErrors())
            envArg->LogScriptError("Error: setter method is null.");
        }
    }
}

// FUNCTION: 0x00982D00
const GASString& GASValue::GetCharacterNamePath(GASEnvironment* envArg) const
{

    if(V.pCharHandle)
    if(V.pCharHandle->ResolveCharacter(envArg->GetMovieRoot()))
    return V.pCharHandle->GetNamePath();
    return envArg->GetBuiltin(GASBuiltin_empty_);
}

// FUNCTION: 0x00983430
GASValue& GASFnCall::Arg(int nArg) const
{
    GASSERT(nArg < NArgs);
    return Env->Bottom(FirstArgBottomIndex - nArg);
}

GFxLog* GASFnCall::GetLog() const
{
    return Env->GetLog();
}

bool GASFnCall::IsVerboseAction() const
{
    return Env->IsVerboseAction();
}

bool GASFnCall::IsVerboseActionErrors() const
{
    return Env->IsVerboseActionErrors();
}

bool GASFnCall::CheckThisPtr
(UInt typeArg, const char* classNameArg, const char* srcfileArg, int lineArg) const
{
    if (!ThisPtr || ThisPtr->GetObjectType() != (GASObjectInterface::ObjectType)typeArg)
    {
#ifdef GFC_BUILD_DEBUG
        Env->LogScriptError
        ("Error: Null or invalid 'this' is used for a method of %s class, file %s, line %d\n",
        classNameArg, srcfileArg, lineArg);
#else
        GUNUSED2(srcfileArg, lineArg);
        Env->LogScriptError
        ("Error: Null or invalid 'this' is used for a method of %s class.\n",
        classNameArg);
#endif
        return false;
    }
    return true;
}
