// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS /Iinclude/gfx
#include "gfx/GFxValue.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxStringBuiltins.h"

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
