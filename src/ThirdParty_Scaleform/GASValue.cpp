// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxFunction.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxASString.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxValue.h"

#include <ctype.h>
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

// FUNCTION: 0x00983240
GASObjectInterface* GASValue::ToObjectInterface(const GASEnvironment* environment) const
{
    if (T.Type == CHARACTER)
        return ToASCharacter(environment);
    return ToObject(environment);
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
