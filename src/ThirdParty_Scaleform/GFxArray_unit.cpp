// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxArray.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxLog.h"
#include "gfx/GContainers.h"

#include <stdlib.h>
// FUNCTION: 0x009B5D90
static bool GAS_ParseNumber(const char* strArg, GASNumber* retValArg)
{
    if(strArg && *strArg)
    {
        if((*strArg >= '0' && *strArg <= '9') ||
        *strArg == '+' ||
        *strArg == '-' ||
        *strArg == '.')
        {
            char* endVar;
            *retValArg = (GASNumber)strtod(strArg, &endVar);
            if(endVar == 0 || *endVar == 0)
            {
                return true;
            }
        }
    }
    return false;
}

int GASArraySortFunctor::Compare(const GASValue* aArg, const GASValue* bArg) const
{
    GASValue dummyVar;
    if(aArg == 0) aArg = &dummyVar;
    if(bArg == 0) bArg = &dummyVar;
    int cmpValVar = 0;

    if(Func != NULL)
    {
        GASValue retValVar;
        Env->Push(*bArg);
        Env->Push(*aArg);

        GASFnCall fnVar(&retValVar, This, Env, 2, Env->GetTopIndex());

        Func(fnVar);
        Env->Drop(2);
        if(fnVar.Result)
        {
            cmpValVar = (int)fnVar.Result->ToNumber(Env);
            return (Flags & GASArrayObject::SortFlags_Descending) ? -cmpValVar : cmpValVar;
        }
    }
    else
    {
        bool numericAVar = false;
        bool numericBVar = false;
        GASNumber valAVar=0;
        GASNumber valBVar=0;

        if(Flags & GASArrayObject::SortFlags_Numeric)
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

        if(numericAVar && numericBVar)
        {
            if(valAVar < valBVar) cmpValVar = -1;
            if(valBVar < valAVar) cmpValVar = 1;
            return (Flags & GASArrayObject::SortFlags_Descending) ? -cmpValVar : cmpValVar;
        }
        else
        {
            GASString saVar(aArg->ToString(Env));
            GASString sbVar(bArg->ToString(Env));

            cmpValVar = (Flags & GASArrayObject::SortFlags_CaseInsensitive)?
            GFxString::CompareNoCase(saVar.ToCStr(), sbVar.ToCStr()) :
            ::gfc_strcmp (saVar.ToCStr(), sbVar.ToCStr());
            return (Flags & GASArrayObject::SortFlags_Descending) ? -cmpValVar : cmpValVar;
        }
    }
    return 0;
}

// FUNCTION: 0x009B6520
bool GASArrayObject::RecursionLimitReached() const
{
    if(RecursionCount >= 255)
    {
        LogPtr->LogScriptError("256 levels of recursion is reached\n");
        return true;
    }
    return false;
}

// FUNCTION: 0x009B6E20
void GASArrayObject::DetachAll()
{
    Elements.clear();
}

// FUNCTION: 0x009B68B0
void GASArrayObject::PopBack()
{
    if(Elements.size())
    {
        Resize((int)(Elements.size() - 1));
    }
}

// FUNCTION: 0x009B68D0
void GASArrayObject::RemoveElements(int startArg, int countArg)
{
    if(Elements.size())
    {
        int iVar;
        for(iVar = 0; iVar < countArg; iVar++)
        {
            delete Elements[startArg + iVar];
        }
        for(iVar = startArg + countArg; iVar < (int)Elements.size(); iVar++)
        {
            Elements[iVar - countArg] = Elements[iVar];
            Elements[iVar] = 0;
        }
        Elements.resize(Elements.size() - countArg);
    }
}

// FUNCTION: 0x009B6000
void GASArrayObject::SetElement(int iArg, const GASValue& valArg)
{
    if (iArg < 0 || iArg >= int(Elements.size ())) return;

    if(Elements[iArg] == 0) Elements[iArg] = new GASValue;
    *Elements[iArg] = valArg;
}

// FUNCTION: 0x009B6050
void GASArrayObject::Reverse()
{
    int iVar = 0;
    int jVar = (int)Elements.size() - 1;
    while(iVar < jVar)
    {
        GTL::gswap(Elements[iVar], Elements[jVar]);
        ++iVar;
        --jVar;
    }
}

void GAS_ArrayConcat(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Array, "Array");
    GASArrayObject* pThisVar = (GASArrayObject*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    GPtr<GASArrayObject> aoVar = static_cast<GASArrayObject*>(
    fnArg.Env->OperatorNew(fnArg.Env->GetBuiltin(GASBuiltin_Array)).GetPtr());
    aoVar->Concat(pThisVar);
    for(int iVar = 0; iVar < fnArg.NArgs; iVar++)
    {
        aoVar->Concat(fnArg.Arg(iVar));
    }
    fnArg.Result->SetAsObject(aoVar.GetPtr());
}

void GAS_ArrayJoin(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Array, "Array");
    GASArrayObject* pThisVar = (GASArrayObject*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    const char* joinVar;
    if (fnArg.NArgs == 0)
    {
        joinVar = pThisVar->JoinToString(fnArg.Env, ",");
    }
    else
    {
        GASString sa0Var(fnArg.Arg(0).ToString(fnArg.Env));
        joinVar = pThisVar->JoinToString(fnArg.Env, sa0Var.ToCStr());
    }
    fnArg.Result->SetString(fnArg.Env->CreateString(joinVar));
}

void GAS_ArrayPop(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Array, "Array");
    GASArrayObject* pThisVar = (GASArrayObject*) fnArg.ThisPtr;
    GASSERT(pThisVar);
    if(pThisVar->GetSize())
    {
        GASValue* pValVar = pThisVar->GetElementPtr(pThisVar->GetSize() - 1);
        if(pValVar) *fnArg.Result = *pValVar;
        else fnArg.Result->SetUndefined();
        pThisVar->PopBack();
    }
    else
    {
        fnArg.Result->SetUndefined();
    }
}

void GAS_ArrayPush(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Array, "Array");
    GASArrayObject* pThisVar = (GASArrayObject*) fnArg.ThisPtr;
    GASSERT(pThisVar);
    for(int iVar = 0; iVar < fnArg.NArgs; iVar++)
    {
        pThisVar->PushBack(fnArg.Arg(iVar));
    }
    fnArg.Result->SetInt(pThisVar->GetSize());
}

void GAS_ArrayReverse(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Array, "Array");
    GASArrayObject* thisVar = (GASArrayObject*) fnArg.ThisPtr;
    GASSERT(thisVar);
    thisVar->Reverse();

    fnArg.Result->SetAsObject(thisVar);
}

void GAS_ArrayShift(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Array, "Array");
    GASArrayObject* pThisVar = (GASArrayObject*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if(pThisVar->GetSize() == 0)
    {
        fnArg.Result->SetUndefined();
        return;
    }

    GASValue* pValVar = pThisVar->GetElementPtr(0);
    if(pValVar) *fnArg.Result = *pValVar;
    else fnArg.Result->SetUndefined();
    pThisVar->PopFront();
}

void GAS_ArraySlice(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Array, "Array");
    GASArrayObject* pThisVar = (GASArrayObject*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    int startVar = 0;
    int endVar = pThisVar->GetSize();
    if (fnArg.NArgs >= 1)
    {
        startVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
        if(startVar < 0) startVar += pThisVar->GetSize();
        if(startVar < 0) startVar = 0;
        if(startVar > pThisVar->GetSize()) startVar = pThisVar->GetSize();
    }
    if (fnArg.NArgs >= 2)
    {
        endVar = (int) fnArg.Arg(1).ToNumber(fnArg.Env);
        if(endVar < 0) endVar += pThisVar->GetSize();
        if(endVar < 0) endVar = 0;
        if(endVar > pThisVar->GetSize()) endVar = pThisVar->GetSize();
    }

    GPtr<GASArrayObject> aoVar = static_cast<GASArrayObject*>(
    fnArg.Env->OperatorNew(fnArg.Env->GetBuiltin(GASBuiltin_Array)).GetPtr() );
    for(int iVar = startVar; iVar < endVar; iVar++)
    {
        if(pThisVar->GetElementPtr(iVar) != 0)
        {
            aoVar->PushBack(*pThisVar->GetElementPtr(iVar));
        }
        else
        {
            aoVar->PushBack();
        }
    }
    fnArg.Result->SetAsObject(aoVar.GetPtr());
}

void GAS_ArraySort(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Array, "Array");
    GASArrayObject* pThisVar = (GASArrayObject*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    GASFunctionRef scriptFunctorVar;
    int flagsVar = 0;
    if(fnArg.NArgs >= 1)
    {
        if(fnArg.Arg(0).IsFunction()) scriptFunctorVar = fnArg.Arg(0).ToFunction();
        else flagsVar = (int)fnArg.Arg(0).ToNumber(fnArg.Env);
    }

    if(scriptFunctorVar != NULL && fnArg.NArgs >= 2)
    {
        flagsVar = (int)fnArg.Arg(1).ToNumber(fnArg.Env);
    }

    GPtr<GASArrayObject> retArrayVar = static_cast<GASArrayObject*>(
    fnArg.Env->OperatorNew(fnArg.Env->GetBuiltin(GASBuiltin_Array)).GetPtr());
    retArrayVar->ShallowCopyFrom(*pThisVar);

    GASArraySortFunctor sortFunctorVar(retArrayVar,
    flagsVar,
    scriptFunctorVar,
    fnArg.Env,
    pThisVar->GetLogPtr());
    retArrayVar->Sort(sortFunctorVar);

    bool uniqueSortFailedVar = false;
    if(flagsVar & GASArrayObject::SortFlags_UniqueSort)
    {
        int iVar;
        for(iVar = 1; iVar < retArrayVar->GetSize(); iVar++)
        {
            if(sortFunctorVar.Compare(retArrayVar->GetElementPtr(iVar-1),
            retArrayVar->GetElementPtr(iVar)) == 0)
            {
                uniqueSortFailedVar = true;
                break;
            }
        }
    }

    if(uniqueSortFailedVar)
    {
        fnArg.Result->SetInt(0);
        retArrayVar->DetachAll();
        return;
    }

    if(flagsVar & GASArrayObject::SortFlags_ReturnIndexedArray)
    {
        retArrayVar->MakeDeepCopy();
        fnArg.Result->SetAsObject(retArrayVar);
    }
    else
    {
        pThisVar->ShallowCopyFrom(*retArrayVar);
        retArrayVar->DetachAll();
        fnArg.Result->SetAsObject(pThisVar);
    }
}

void GAS_ArraySortOn(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Array, "Array");
    GASArrayObject* pThisVar = (GASArrayObject*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    GTL::garray_cc<GASString> fieldNamesVar(fnArg.Env->GetBuiltin(GASBuiltin_empty_));
    GTL::garray<int> fieldFlagsVar;
    int commonFlagsVar = 0;

    if(fnArg.NArgs == 0)
    {
        fnArg.Result->SetUndefined();
        return;
    }

    int iVar;
    GASString dummyNameVar(fnArg.Env->GetBuiltin(GASBuiltin_undefined_));

    if(fnArg.NArgs >= 1)
    {

        GASObject* fieldsVar = fnArg.Arg(0).ToObject();
        if(fieldsVar && fieldsVar->GetObjectType() == GASObjectInterface::Object_Array)
        {
            GASArrayObject* pFieldArrayVar = (GASArrayObject*)fieldsVar;
            for(iVar = 0; iVar < pFieldArrayVar->GetSize(); iVar++)
            {
                const GASValue* pNameVar = pFieldArrayVar->GetElementPtr(iVar);

                fieldNamesVar.push_back(pNameVar ? pNameVar->ToString(fnArg.Env) : dummyNameVar);
            }
        }
        else
        {
            fieldNamesVar.push_back(fnArg.Arg(0).ToString(fnArg.Env));
        }
    }

    for(iVar = 0; iVar < (int)fieldNamesVar.size(); iVar++)
    {
        fieldFlagsVar.push_back(0);
    }

    if(fnArg.NArgs >= 2)
    {

        GASObject* flagsVar = fnArg.Arg(1).ToObject();
        if(flagsVar && flagsVar->GetObjectType() == GASObjectInterface::Object_Array)
        {
            GASArrayObject* pFlagsArrayVar = (GASArrayObject*)flagsVar;
            for(iVar = 0; iVar < pFlagsArrayVar->GetSize() &&
            iVar < (int)fieldNamesVar.size(); iVar++)
            {
                const GASValue* pFlagsVar = pFlagsArrayVar->GetElementPtr(iVar);
                if(pFlagsVar)
                {
                    fieldFlagsVar[iVar] = (int)pFlagsVar->ToNumber(fnArg.Env);
                }
            }
        }
        else
        {
            commonFlagsVar = (int)fnArg.Arg(1).ToNumber(fnArg.Env);
            for(iVar = 0; iVar < (int)fieldNamesVar.size(); iVar++)
            {
                fieldFlagsVar[iVar] = commonFlagsVar;
            }
        }
    }

    GPtr<GASArrayObject> retArrayVar = static_cast<GASArrayObject*>(
    fnArg.Env->OperatorNew(fnArg.Env->GetBuiltin(GASBuiltin_Array)).GetPtr());
    retArrayVar->ShallowCopyFrom(*pThisVar);

    GASArraySortOnFunctor sortFunctorVar(retArrayVar,
    fieldNamesVar,
    fieldFlagsVar,
    fnArg.Env,
    pThisVar->GetLogPtr());
    retArrayVar->Sort(sortFunctorVar);

    bool uniqueSortFailedVar = false;
    if(commonFlagsVar & GASArrayObject::SortFlags_UniqueSort)
    {
        int iVar;
        for(iVar = 1; iVar < retArrayVar->GetSize(); iVar++)
        {
            if(sortFunctorVar.Compare(retArrayVar->GetElementPtr(iVar-1), retArrayVar->GetElementPtr(iVar)) == 0)
            {
                uniqueSortFailedVar = true;
                break;
            }
        }
    }

    if(uniqueSortFailedVar)
    {
        fnArg.Result->SetInt(0);
        return;
    }

    if(commonFlagsVar & GASArrayObject::SortFlags_ReturnIndexedArray)
    {
        retArrayVar->MakeDeepCopy();
        fnArg.Result->SetAsObject(retArrayVar);
    }
    else
    {
        pThisVar->ShallowCopyFrom(*retArrayVar);
        retArrayVar->DetachAll();
        fnArg.Result->SetAsObject(pThisVar);
    }
}

void GAS_ArraySplice(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Array, "Array");
    GASArrayObject* pThisVar = (GASArrayObject*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs == 0)
    {
        fnArg.Result->SetUndefined();
        return;
    }

    int startVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    if(startVar < 0) startVar += pThisVar->GetSize();
    if(startVar < 0) startVar = 0;
    if(startVar > pThisVar->GetSize()) startVar = pThisVar->GetSize();

    int countVar = pThisVar->GetSize() - startVar;
    if (fnArg.NArgs >= 2)
    {
        countVar = (int) fnArg.Arg(1).ToNumber(fnArg.Env);
        if(countVar < 0) countVar = 0;
        if(startVar + countVar >= pThisVar->GetSize())
        {
            countVar = pThisVar->GetSize() - startVar;
        }
    }

    int iVar;

    GPtr<GASArrayObject> aoVar = static_cast<GASArrayObject*>(
    fnArg.Env->OperatorNew(fnArg.Env->GetBuiltin(GASBuiltin_Array)).GetPtr());
    for(iVar = 0; iVar < countVar; iVar++)
    {
        if(pThisVar->GetElementPtr(startVar + iVar) != 0)
        {
            aoVar->PushBack(*pThisVar->GetElementPtr(startVar + iVar));
        }
        else
        {
            aoVar->PushBack();
        }
    }
    fnArg.Result->SetAsObject(aoVar.GetPtr());

    if(countVar)
    {
        pThisVar->RemoveElements(startVar, countVar);
    }

    if (fnArg.NArgs >= 3)
    {
        pThisVar->InsertEmpty(startVar, fnArg.NArgs - 2);
        for(iVar = 2; iVar < fnArg.NArgs; iVar++)
        {
            pThisVar->SetElement(startVar + iVar - 2, fnArg.Arg(iVar));
        }
    }
}

void GAS_ArrayToString(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Array, "Array");
    GASArrayObject* pThisVar = (GASArrayObject*) fnArg.ThisPtr;
    GASSERT(pThisVar);
    GASRecursionGuard rgVar(pThisVar);
    if(pThisVar->RecursionLimitReached())
    {
        fnArg.Result->SetString(fnArg.Env->GetBuiltin(GASBuiltin_empty_));
    }
    else
    {
        fnArg.Result->SetString(fnArg.Env->CreateString(pThisVar->JoinToString(fnArg.Env, ",")));
    }
}

void GAS_ArrayUnshift(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Array, "Array");
    GASArrayObject* pThisVar = (GASArrayObject*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if(fnArg.NArgs > 0)
    {
        pThisVar->InsertEmpty(0, fnArg.NArgs);
        for(int iVar = 0; iVar < fnArg.NArgs; iVar++)
        {
            pThisVar->SetElement(iVar, fnArg.Arg(iVar));
        }
    }
    fnArg.Result->SetInt(pThisVar->GetSize());
}

void GAS_ArrayValueOf(const GASFnCall& fnArg)
{

    GAS_ArrayToString (fnArg);
}

static const GASNameNumber GASArrayConstTable[] =
{
    { "CASEINSENSITIVE", GASArrayObject::SortFlags_CaseInsensitive },
    { "DESCENDING", GASArrayObject::SortFlags_Descending },
    { "NUMERIC", GASArrayObject::SortFlags_Numeric },
    { "RETURNINDEXEDARRAY", GASArrayObject::SortFlags_ReturnIndexedArray },
    { "UNIQUESORT", GASArrayObject::SortFlags_UniqueSort },
    { 0, 0 }
};

static const GASNameFunction GASArrayFunctionTable[] =
{
    { "concat", &GAS_ArrayConcat },
    { "join", &GAS_ArrayJoin },
    { "pop", &GAS_ArrayPop },
    { "push", &GAS_ArrayPush },
    { "reverse", &GAS_ArrayReverse },
    { "shift", &GAS_ArrayShift },
    { "slice", &GAS_ArraySlice },
    { "sort", &GAS_ArraySort },
    { "sortOn", &GAS_ArraySortOn },
    { "splice", &GAS_ArraySplice },
    { "toString", &GAS_ArrayToString },
    { "unshift", &GAS_ArrayUnshift },
    { "valueOf", &GAS_ArrayValueOf },
    { 0, 0 }
};

// FUNCTION: 0x009B5DE0
int GASArrayObject::ParseIndex(const GASString& nameArg)
{
    const char* pVar = nameArg.ToCStr();
    while(*pVar && *pVar >= '0' && *pVar <= '9')
    {
        pVar++;
    }
    if(*pVar) return -1;
    return atoi(nameArg.ToCStr());
}

// FUNCTION: 0x009B64C0
bool GASArrayObject::HasMember(GASStringContext *scArg, const GASString& nameArg, bool inclPrototypesArg)
{
    int idxVar;
    if((idxVar = ParseIndex(nameArg)) >= 0)
    {
        if (idxVar >= (int)Elements.size() || Elements[idxVar] == NULL ||
        Elements[idxVar]->IsUndefined() || Elements[idxVar]->IsNull())
        return false;
        return true;
    }
    return GASObject::HasMember(scArg, nameArg, inclPrototypesArg);
}

