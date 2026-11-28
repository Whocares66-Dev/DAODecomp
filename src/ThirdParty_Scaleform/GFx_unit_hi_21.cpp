// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GMatrix2D.h"
#include "gfx/GTypes2DF.h"

// Moves the matrix to the rectangle's origin and scales down a rectangle larger
// than 32767 in either dimension; returns the (clamped) rectangle at the
// origin.
// From src/ThirdParty_Scaleform/0x009AF720_FUN_009AF720.cpp
// FUNCTION: 0x009AF720
void FUN_009AF720(GMatrix2D *matrix, const GRectF *rect, GRectF *out)
{
    matrix->PrependTranslation(rect->Left, rect->Top);
    Float sx = 1.0f;
    Float w = rect->Width();
    if (w > 32767.0)
    {
        sx = w / 32767.0f;
        w = 32767.0f;
    }
    Float sy = 1.0f;
    Float h = rect->Height();
    if (h > 32767.0)
    {
        sy = h / 32767.0f;
        h = 32767.0f;
    }
    matrix->PrependScaling(sx, sy);
    out->SetRect(0, 0, GSizeF(w, h));
}

#include "gfx/GFxArray.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxLog.h"
#include "gfx/GContainers.h"
#include <stdlib.h>

__forceinline GASFnCall::~GASFnCall()
{
}

static bool GAS_ParseNumber(const char *strArg, GASNumber *retValArg)
{
    if (strArg == 0 || *strArg == 0)
        return false;
    char lead = *strArg;
    if ((lead >= '0' && lead <= '9') || lead == '+' || lead == '-' || lead == '.')
    {
        char *tail;
        *retValArg = (GASNumber)strtod(strArg, &tail);
        if (tail == 0 || *tail == 0)
            return true;
    }
    return false;
}

// Compares two GASValues for Array.sort / sortOn using callback, numeric, or
// string comparison.
// From src/ThirdParty_Scaleform/0x009B73F0_FUN_009B73F0.cpp
// FUNCTION: 0x009B73F0
int GASArraySortFunctor::Compare(const GASValue *aArg, const GASValue *bArg) const
{
    GASValue dummyVar;
    if (aArg == 0)
        aArg = &dummyVar;
    if (bArg == 0)
        bArg = &dummyVar;
    int cmpValVar = 0;

    if (Func != NULL)
    {
        GASValue retValVar;
        Env->Push(*bArg);
        Env->Push(*aArg);

        GASFnCall fnVar(&retValVar, This, Env, 2, Env->GetTopIndex());

        Func.Invoke(fnVar);
        Env->Drop(2);
        if (fnVar.Result)
        {
            cmpValVar = (int)fnVar.Result->ToNumber(Env);
            return (Flags & GASArrayObject::SortFlags_Descending) ? -cmpValVar : cmpValVar;
        }
    }
    else
    {
        bool numericAVar = false;
        bool numericBVar = false;
        GASNumber valAVar = 0;
        GASNumber valBVar = 0;

        if (Flags & GASArrayObject::SortFlags_Numeric)
        {

            if (aArg->IsNumber())
            {
                valAVar = aArg->ToNumber(Env);
                numericAVar = true;
            }
            else
            {
                GASString saVar(aArg->ToString(Env));
                numericAVar = GAS_ParseNumber(saVar.ToCStr(), &valAVar);
            }

            if (bArg->IsNumber())
            {
                valBVar = bArg->ToNumber(Env);
                numericBVar = true;
            }
            else
            {
                GASString sbVar(bArg->ToString(Env));
                numericBVar = GAS_ParseNumber(sbVar.ToCStr(), &valBVar);
            }
        }

        if (numericAVar && numericBVar)
        {
            if (valAVar < valBVar)
                cmpValVar = -1;
            if (valBVar < valAVar)
                cmpValVar = 1;
            return (Flags & GASArrayObject::SortFlags_Descending) ? -cmpValVar : cmpValVar;
        }
        else
        {
            GASString saVar(aArg->ToString(Env));
            GASString sbVar(bArg->ToString(Env));

            cmpValVar = (Flags & GASArrayObject::SortFlags_CaseInsensitive)
                            ? GFxString::CompareNoCase(saVar.ToCStr(), sbVar.ToCStr())
                            : ::gfc_strcmp(saVar.ToCStr(), sbVar.ToCStr());
            return (Flags & GASArrayObject::SortFlags_Descending) ? -cmpValVar : cmpValVar;
        }
    }
    return 0;
}
