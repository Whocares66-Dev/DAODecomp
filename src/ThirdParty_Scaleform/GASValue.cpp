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

static void GAS_CheckForListenersMemLeak(GASObject* object);
#include <stdlib.h>
#include <string.h>

static bool StringToNumber(GASNumber* result, const char* text)
{
    char* tail = 0;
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
            const char* digits = text;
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

// FUNCTION: 0x0091F990 GASValue::~GASValue

// FUNCTION: 0x0091F9A0 GASValue::SetString
extern void (GASValue::*const SetActionString)(const GASString&) = &GASValue::SetString;

// FUNCTION: 0x0091F9D0 GASValue::SetNumber
extern void (GASValue::*const SetActionNumber)(GASNumber) = &GASValue::SetNumber;

// FUNCTION: 0x0091F9F0 GASValue::SetBool
extern void (GASValue::*const SetActionBoolean)(bool) = &GASValue::SetBool;

// FUNCTION: 0x0092A5A0 GASValue::SetInt
extern void (GASValue::*const SetActionInteger)(int) = &GASValue::SetInt;

// FUNCTION: 0x00982A50
GASValue::GASValue(const GASValue& source)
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

// FUNCTION: 0x00982C30
GASValue::GASValue(GASCFunctionPtr funcArg)
{
    T.Type = FUNCTION;
    V.FunctionValue.Init(*new GASCFunctionObject(funcArg));
}

// A property value: type PROPERTY holding a new GASValueProperty of the getter and setter.
// FUNCTION: 0x00982ED0
GASValue::GASValue(const GASFunctionRef& getter, const GASFunctionRef& setter)
{
    T.Type = PROPERTY;
    V.pProperty = new GASValueProperty(getter, setter);
}

// FUNCTION: 0x00983240
GASObjectInterface* GASValue::ToObjectInterface(const GASEnvironment* environment) const
{
    if (T.Type == CHARACTER)
        return ToASCharacter(environment);
    return ToObject(environment);
}

// FUNCTION: 0x00983280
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

// FUNCTION: 0x00983360
void GASValue::DropRefs()
{
    switch(T.Type)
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

// FUNCTION: 0x00983480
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
GASString GASValue::ToStringImpl(GASEnvironment* envArg, int precisionArg, bool debugArg) const
{
    GASSERT(envArg);
    GASString stringValVar(envArg->GetBuiltin(GASBuiltin_empty_));

    switch (T.Type)
    {
    case STRING:
        stringValVar.AssignNode(V.pStringNode);
        break;

    case NUMBER:
        {
            GFxString stringValueVar;
            GASNumberUtil::ToString(NV.NumberValue, stringValueVar, (precisionArg < 0) ? 10 : -precisionArg);
            stringValVar = envArg->CreateString(stringValueVar);
        }
        break;

    case INTEGER:
        {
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
    case CHARACTER:
        {
            GASValue toStringFuncVar;
            GASObjectInterface* iobjVar = ToObjectInterface(envArg);

            if (!debugArg && iobjVar &&
                iobjVar->GetMemberRaw(envArg->GetSC(),
                    envArg->GetBuiltin(GASBuiltin_toString), &toStringFuncVar))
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
                const char* textVar;

                if ((T.Type == OBJECT) && V.pObjectValue &&
                    (textVar = V.pObjectValue->GetTextValue(envArg)) != 0)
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
GASString GASValue::ToString(GASEnvironment* envArg, int recisionArg) const
{
    return ToStringImpl(envArg, recisionArg, 0);
}

// FUNCTION: 0x00983A20
GASNumber GASValue::ToNumber(GASEnvironment* environment) const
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
        GASObjectInterface* object = ToObjectInterface(environment);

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

            const char* text = object->GetTextValue(environment);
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
