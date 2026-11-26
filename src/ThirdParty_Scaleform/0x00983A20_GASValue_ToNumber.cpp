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

// FUNCTION: 0x00983A20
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
