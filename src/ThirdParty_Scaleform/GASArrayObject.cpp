// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxArray.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxLog.h"
#include "gfx/GContainers.h"
#include <stdlib.h>
#include <ctype.h>

template <> void GASArrayObject::Sort<GASArraySortFunctor>(GASArraySortFunctor &sf);

// FUNCTION: 0x009B5D70
GASRecursionGuard::GASRecursionGuard(const GASArrayObject *pThis) : ThisPtr(pThis)
{
    ThisPtr->CallProlog();
}

void (GASArrayObject::*EmitGASArrayObject_SortFunctor())(GASArraySortFunctor &)
{
    return &GASArrayObject::Sort<GASArraySortFunctor>;
}

extern const GASNameFunction g_gasArrayFunctionTable[];

extern const GASNameNumber g_gasArraySortFlags[];

static __forceinline GPtr<GASArrayObject> NewArray(GASEnvironment *env, const GASString &name)
{
    return *static_cast<GASArrayObject *>(env->OperatorNew(env->GetGC()->pGlobal, name));
}

GASArraySortOnFunctor::GASArraySortOnFunctor(GASObjectInterface *pThis, const GTL::garray_cc<GASString> &fieldArray,
                                             const GTL::garray<int> &flagsArray, GASEnvironment *env, const GFxLog *log)
    : This(pThis), FieldArray(&fieldArray), Env(env), LogPtr(log)
{
    FunctorArray.resize(flagsArray.size());
    for (UPInt i = 0; i < FunctorArray.size(); ++i)
    {
        FunctorArray[i] = GASArraySortFunctor(pThis, flagsArray[i], GASFunctionRef(), env, log);
    }
}

// FUNCTION: 0x009B5D80
GASRecursionGuard::~GASRecursionGuard()
{
    ThisPtr->CallEpilog();
}

// FUNCTION: 0x009B5D90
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

// FUNCTION: 0x009B5DE0
int GASArrayObject::ParseIndex(const GASString &nameArg)
{
    const char *cursor = nameArg.ToCStr();
    while (*cursor != 0 && *cursor >= '0' && *cursor <= '9')
        cursor++;
    if (*cursor != 0)
        return -1;
    return atoi(nameArg.ToCStr());
}

// FUNCTION: 0x009B5E20
void GASArrayObject::InitArray(const GASFnCall &fn)
{
    GASValue index;
    for (int i = 0; i < fn.NArgs; i++)
    {
        index.SetInt(i);
        SetMember(fn.Env, index.ToString(fn.Env), fn.Arg(i));
    }
}

// FUNCTION: 0x009B5ED0
void GASArrayObject::MakeDeepCopy()
{
    for (UPInt i = 0; i < Elements.size(); ++i)
    {
        if (Elements[i])
            Elements[i] = new GASValue(*Elements[i]);
    }
}

template <> void GASArrayObject::Sort<GASArraySortOnFunctor>(GASArraySortOnFunctor &sf);

// FUNCTION: 0x009B5F30
const char *GASArrayObject::JoinToString(GASEnvironment *pEnv, const char *pDelimiter) const
{
    StringValue = "";
    GASValue undefinedVal;
    for (UPInt i = 0; i < Elements.size(); ++i)
    {
        if (i)
            StringValue += pDelimiter;
        if (Elements[i])
        {
            GASString s = Elements[i]->ToString(pEnv);
            StringValue += s.ToCStr();
        }
        else
        {
            GASString s = undefinedVal.ToString(pEnv);
            StringValue += s.ToCStr();
        }
    }
    return StringValue.ToCStr();
}

// FUNCTION: 0x009B6000
void GASArrayObject::SetElement(int iArg, const GASValue &valArg)
{
    if (iArg < 0 || iArg >= int(Elements.size()))
        return;
    if (Elements[iArg] == 0)
        Elements[iArg] = new GASValue;
    *Elements[iArg] = valArg;
}

// FUNCTION: 0x009B6050
void GASArrayObject::Reverse()
{
    for (int lo = 0, hi = (int)Elements.size() - 1; lo < hi; ++lo, --hi)
        GTL::gswap(Elements[lo], Elements[hi]);
}

// FUNCTION: 0x009B6080
void GASArrayProto::join(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Array, "Array");
    GASArrayObject *pThis = (GASArrayObject *)fn.ThisPtr;
    GASSERT(pThis);

    const char *retVal;
    if (fn.NArgs == 0)
        retVal = pThis->JoinToString(fn.Env, ",");
    else
    {
        GASString sa(fn.Arg(0).ToString(fn.Env));
        retVal = pThis->JoinToString(fn.Env, sa.ToCStr());
    }
    fn.Result->SetString(fn.Env->CreateString(retVal));
}

// FUNCTION: 0x009B6160
void GASArrayProto::reverse(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Array, "Array");
    GASArrayObject *pThis = (GASArrayObject *)fn.ThisPtr;
    GASSERT(pThis);

    pThis->Reverse();
    fn.Result->SetAsObject(pThis);
}

// FUNCTION: 0x009B61B0
bool GASArrayObject::GetMember(GASEnvironment *penv, const GASValue &name, GASValue *val)
{
    if (name.IsNumber())
    {
        int index = (int)name.ToNumber(penv);
        if (index >= 0)
        {
            if (index < GetSize() && Elements[index])
                *val = *Elements[index];
            else
                val->SetUndefined();
            return true;
        }
    }
    return GASObject::GetMember(penv, name, val);
}

// An element by index, the element count for "length", else the object's member.
// FUNCTION: 0x009B6230
bool GASArrayObject::GetMemberRaw(GASStringContext *psc, const GASString &name, GASValue *val)
{
    int index = ParseIndex(name);
    if (index >= 0)
    {
        if (index < (int)Elements.size() && Elements[index])
            *val = *Elements[index];
        else
            val->SetUndefined();
        return true;
    }
    if (psc->GetBuiltin(GASBuiltin_length).CompareBuiltIn_CaseCheck(name, psc->IsCaseSensitive()) &&
        (Elements.size() > 0 || !HasMember(psc, name, false)))
    {
        val->SetInt((int)Elements.size());
        return true;
    }
    return GASObject::GetMemberRaw(psc, name, val);
}

// Shared ICF stub (0x008CC510).
GASObjectInterface::ObjectType GASArrayObject::GetObjectType() const
{
    return Object_Array;
}

// FUNCTION: 0x009B6310
bool GASArrayObject::DeleteMember(GASStringContext *psc, const GASString &name)
{
    // delete array[n] leaves the element undefined.
    if (name.GetSize() > 0 && isdigit(name[0]))
    {
        int index;
        if ((index = ParseIndex(name)) >= 0)
        {
            SetElement(index, GASValue());
            return true;
        }
        return false;
    }
    return GASObject::DeleteMember(psc, name);
}

// FUNCTION: 0x009B6390
void GASArrayObject::VisitMembers(GASStringContext *psc, MemberVisitor *pvisitor, UInt visitFlags) const
{
    GASObject::VisitMembers(psc, pvisitor, visitFlags);

    UPInt i, n = Elements.size();
    UPInt n1 = (n > GASBuiltinConst_DigitMax_) ? (GASBuiltinConst_DigitMax_ + 1) : n;
    char buffer[20];

    for (i = 0; i < n1; ++i)
    {
        if (!Elements[i])
            continue;
        pvisitor->Visit(psc->GetBuiltin((GASBuiltinType)(GASBuiltin_0 + i)), *Elements[i], 0);
    }
    for (; i < n; ++i)
    {
        if (!Elements[i])
            continue;
        gfc_sprintf(buffer, sizeof(buffer), "%d", i);
        pvisitor->Visit(psc->CreateString(buffer), *Elements[i], 0);
    }
}

// FUNCTION: 0x009B64C0
bool GASArrayObject::HasMember(GASStringContext *scArg, const GASString &nameArg, bool inclPrototypesArg)
{
    int slot = ParseIndex(nameArg);
    if (slot >= 0)
    {
        if (slot >= (int)Elements.size() || Elements[slot] == NULL || Elements[slot]->IsUndefined() ||
            Elements[slot]->IsNull())
            return false;
        return true;
    }
    return GASObject::HasMember(scArg, nameArg, inclPrototypesArg);
}

// FUNCTION: 0x009B6520
bool GASArrayObject::RecursionLimitReached() const
{
    if (RecursionCount >= 255)
    {
        LogPtr->LogScriptError("256 levels of recursion is reached\n");
        return true;
    }
    return false;
}

// FUNCTION: 0x009B6550
void GASArrayProto::toString(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Array, "Array");
    GASArrayObject *array = static_cast<GASArrayObject *>(fn.ThisPtr);
    GASRecursionGuard guard(array);
    if (array->RecursionLimitReached())
        fn.Result->SetString(fn.Env->GetBuiltin(GASBuiltin_empty_));
    else
        fn.Result->SetString(fn.Env->CreateString(array->JoinToString(fn.Env, ",")));
}

// FUNCTION: 0x009B6630
void GASArrayProto::valueOf(const GASFnCall &fn)
{
    toString(fn);
}

// FUNCTION: 0x009B6640
const char *GASArrayObject::GetTextValue(GASEnvironment *pEnv) const
{
    GASRecursionGuard rg(this);
    if (RecursionLimitReached())
        return "";
    return JoinToString(pEnv, ",");
}

// FUNCTION: 0x009B6690 std::garray<GASArraySortFunctor>::resize_impl

// Copying a GASArraySortOnFunctor (sortOn) copies its per-field comparators.
// FUNCTION: 0x009B6780 std::garray_base<GASArraySortFunctor,std::garray<GASArraySortFunctor> >::operator=
template void GTL::garray_base<GASArraySortFunctor, GTL::garray<GASArraySortFunctor> >::operator=(
    const GTL::garray_base<GASArraySortFunctor, GTL::garray<GASArraySortFunctor> > &);

// FUNCTION: 0x009B67F0
void GASArrayObject::Resize(int newSize)
{
    if (newSize < 0)
        newSize = 0;
    UPInt oldSize = Elements.size();
    // Slots past the new end own their values.
    for (UPInt i = newSize; i < oldSize; ++i)
        delete Elements[i];
    Elements.resize(newSize);
    for (UPInt i = oldSize; i < (UPInt)newSize; ++i)
        Elements[i] = 0;
}

const GASNameFunction g_gasArrayFunctionTable[] = {
    {"concat", &GASArrayProto::concat},     {"join", &GASArrayProto::join},
    {"pop", &GASArrayProto::pop},           {"push", &GASArrayProto::push},
    {"reverse", &GASArrayProto::reverse},   {"shift", &GASArrayProto::shift},
    {"slice", &GASArrayProto::slice},       {"sort", &GASArrayProto::sort},
    {"sortOn", &GASArrayProto::sortOn},     {"splice", &GASArrayProto::splice},
    {"toString", &GASArrayProto::toString}, {"unshift", &GASArrayProto::unshift},
    {"valueOf", &GASArrayProto::valueOf},   {0, 0}};

const GASNameNumber g_gasArraySortFlags[] = {{"CASEINSENSITIVE", 1},    {"DESCENDING", 2}, {"NUMERIC", 16},
                                             {"RETURNINDEXEDARRAY", 8}, {"UNIQUESORT", 4}, {0, 0}};

// FUNCTION: 0x009B6870
void GASArrayObject::ShallowCopyFrom(const GASArrayObject &ao)
{
    Elements.resize(ao.Elements.size());
    for (UPInt i = 0, n = Elements.size(); i < n; ++i)
        Elements[i] = ao.Elements[i];
}

// FUNCTION: 0x009B68B0
void GASArrayObject::PopBack()
{
    int count = (int)Elements.size();
    if (count != 0)
        Resize(count - 1);
}

// FUNCTION: 0x009B68D0
void GASArrayObject::RemoveElements(int startArg, int countArg)
{
    if (Elements.size() != 0)
    {
        for (int k = 0; k < countArg; k++)
            delete Elements[startArg + k];
        for (int from = startArg + countArg; from < (int)Elements.size(); from++)
        {
            Elements[from - countArg] = Elements[from];
            Elements[from] = 0;
        }
        Elements.resize(Elements.size() - countArg);
    }
}

// FUNCTION: 0x009B69D0
void GASArrayObject::InsertEmpty(int start, int count)
{
    int oldSize = (int)Elements.size();
    Elements.resize(oldSize + count);
    if (oldSize)
    {
        for (int i = (int)Elements.size() - 1; i >= start + count; --i)
            Elements[i] = Elements[i - count];
    }
    for (int i = 0; i < count; ++i)
        Elements[start + i] = 0;
}

// FUNCTION: 0x009B6A50
void GASArrayObject::PopFront()
{
    if (Elements.size() == 0)
        return;
    delete Elements[0];
    for (UPInt i = 1; i < Elements.size(); ++i)
        Elements[i - 1] = Elements[i];
    Elements[Elements.size() - 1] = 0;
    Elements.resize(Elements.size() - 1);
}

// FUNCTION: 0x009B6AC0
void GASArrayProto::pop(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Array, "Array");
    GASArrayObject *array = static_cast<GASArrayObject *>(fn.ThisPtr);
    if (array->GetSize() != 0)
    {
        GASValue *value = array->GetElementPtr(array->GetSize() - 1);
        if (value)
            *fn.Result = *value;
        else
            fn.Result->SetUndefined();
        array->PopBack();
    }
    else
        fn.Result->SetUndefined();
}

// FUNCTION: 0x009B6B40
void GASArrayProto::shift(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Array, "Array");
    GASArrayObject *array = static_cast<GASArrayObject *>(fn.ThisPtr);
    if (array->GetSize() == 0)
    {
        fn.Result->SetUndefined();
        return;
    }

    GASValue *value = array->GetElementPtr(0);
    if (value)
        *fn.Result = *value;
    else
        fn.Result->SetUndefined();
    array->PopFront();
}

// FUNCTION: 0x009B6BC0
void GASArrayProto::unshift(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Array, "Array");
    GASArrayObject *array = static_cast<GASArrayObject *>(fn.ThisPtr);
    if (fn.NArgs > 0)
    {
        array->InsertEmpty(0, fn.NArgs);
        for (int i = 0; i < fn.NArgs; ++i)
            array->SetElement(i, fn.Arg(i));
    }
    fn.Result->SetUInt(array->GetSize());
}

// FUNCTION: 0x009B6C50
bool GASArrayObject::SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                               const GASPropFlags &flags)
{
    if (penv->GetBuiltin(GASBuiltin_length).CompareBuiltIn_CaseCheck(name, penv->IsCaseSensitive()))
    {
        int newLength = (int)val.ToNumber(0);
        Resize(newLength < 0 ? 0 : newLength);
        return GASObject::SetMember(penv, name, val, flags);
    }
    int index = ParseIndex(name);
    if (index >= 0)
    {
        if (index >= GetSize())
            Resize(index + 1);
        if (!Elements[index])
            Elements[index] = new GASValue;
        *Elements[index] = val;
        return true;
    }
    return GASObject::SetMember(penv, name, val, flags);
}

// FUNCTION: 0x009B6D50
bool GASArrayObject::SetMember(GASEnvironment *penv, const GASValue &name, const GASValue &val,
                               const GASPropFlags &flags)
{
    if (name.IsNumber())
    {
        int index = (int)name.ToNumber(penv);
        if (index >= 0)
        {
            if (index >= GetSize())
                Resize(index + 1);
            if (!Elements[index])
                Elements[index] = new GASValue;
            *Elements[index] = val;
            return true;
        }
    }
    return GASObject::SetMember(penv, name, val, flags);
}

// FUNCTION: 0x009B6DE0 std::garray_base<GASString,std::garray_cc<GASString> >::push_back

// FUNCTION: 0x009B6E20
void GASArrayObject::DetachAll()
{
    Elements.clear();
}

// FUNCTION: 0x009B6E70
void GASArrayObject::Concat(GASEnvironment *penv, const GASValue &val)
{
    GASRecursionGuard rg(this);
    if (RecursionLimitReached())
        return;

    GASObject *pObj = val.ToObject(penv);
    if (pObj && pObj->GetObjectType() == GASObjectInterface::Object_Array)
    {
        GASArrayObject *pArray = (GASArrayObject *)pObj;
        if (pArray->Elements.size())
        {
            UInt oldSize = (UInt)Elements.size();
            Resize((int)(oldSize + pArray->Elements.size()));
            for (UPInt i = 0; i < pArray->Elements.size(); i++)
                Elements[oldSize + i] = new GASValue(*pArray->Elements[i]);
        }
    }
    else
        Elements.push_back(new GASValue(val));
}

// FUNCTION: 0x009B6F70
void GASArrayObject::PushBack(const GASValue &val)
{
    Elements.push_back(new GASValue(val));
}

// FUNCTION: 0x009B6FB0
void GASArrayObject::PushBack()
{
    Elements.push_back(0);
}

// FUNCTION: 0x009B6FD0
void GASArrayProto::concat(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Array, "Array");
    GASArrayObject *array = static_cast<GASArrayObject *>(fn.ThisPtr);
    GPtr<GASArrayObject> result = NewArray(fn.Env, fn.Env->GetBuiltin(GASBuiltin_Array));
    if (result)
    {
        {
            GASValue thisValue(array);
            result->Concat(fn.Env, thisValue);
        }
        for (int i = 0; i < fn.NArgs; ++i)
            result->Concat(fn.Env, fn.Arg(i));
    }
    fn.Result->SetAsObject(result);
}

// FUNCTION: 0x009B70B0
void GASArrayProto::push(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Array, "Array");
    GASArrayObject *array = static_cast<GASArrayObject *>(fn.ThisPtr);
    for (int i = 0; i < fn.NArgs; ++i)
        array->PushBack(fn.Arg(i));
    fn.Result->SetUInt(array->GetSize());
}

// FUNCTION: 0x009B7130
void GASArrayProto::slice(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Array, "Array");
    GASArrayObject *array = static_cast<GASArrayObject *>(fn.ThisPtr);
    int start = 0;
    int end = array->GetSize();
    if (fn.NArgs >= 1)
    {
        start = (int)fn.Arg(0).ToNumber(fn.Env);
        if (start < 0)
        {
            start += array->GetSize();
            if (start < 0)
                start = 0;
        }
        if (start > array->GetSize())
            start = array->GetSize();
    }
    if (fn.NArgs >= 2)
    {
        end = (int)fn.Arg(1).ToNumber(fn.Env);
        if (end < 0)
        {
            end += array->GetSize();
            if (end < 0)
                end = 0;
        }
        if (end > array->GetSize())
            end = array->GetSize();
    }
    GPtr<GASArrayObject> result = NewArray(fn.Env, fn.Env->GetBuiltin(GASBuiltin_Array));
    if (result)
    {
        for (; start < end; ++start)
        {
            GASValue *value = array->GetElementPtr(start);
            if (value)
                result->PushBack(*value);
            else
                result->PushBack();
        }
    }
    fn.Result->SetAsObject(result);
}

// FUNCTION: 0x009B7250
void GASArrayProto::splice(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Array, "Array");
    GASArrayObject *array = static_cast<GASArrayObject *>(fn.ThisPtr);
    if (fn.NArgs == 0)
    {
        fn.Result->SetUndefined();
        return;
    }

    int start = (int)fn.Arg(0).ToNumber(fn.Env);
    if (start < 0)
    {
        start += array->GetSize();
        if (start < 0)
            start = 0;
    }
    if (start > array->GetSize())
        start = array->GetSize();

    int count = array->GetSize() - start;
    if (fn.NArgs >= 2)
    {
        count = (int)fn.Arg(1).ToNumber(fn.Env);
        if (count < 0)
            count = 0;
        if (start + count >= array->GetSize())
            count = array->GetSize() - start;
    }

    GPtr<GASArrayObject> result = NewArray(fn.Env, fn.Env->GetBuiltin(GASBuiltin_Array));
    if (!result)
        return;

    for (int i = 0; i < count; ++i)
    {
        GASValue *value = array->GetElementPtr(start + i);
        if (value)
            result->PushBack(*value);
        else
            result->PushBack();
    }
    fn.Result->SetAsObject(result);
    if (count != 0)
        array->RemoveElements(start, count);
    if (fn.NArgs >= 3)
    {
        array->InsertEmpty(start, fn.NArgs - 2);
        for (int i = 2; i < fn.NArgs; ++i)
            array->SetElement(start + i - 2, fn.Arg(i));
    }
}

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

// FUNCTION: 0x009B7790 GASArraySortOnFunctor::GASArraySortOnFunctor

// FUNCTION: 0x009B7880
int GASArraySortOnFunctor::Compare(const GASValue *a, const GASValue *b) const
{
    GASValue dummy;
    if (a == 0)
        a = &dummy;
    if (b == 0)
        b = &dummy;
    int cmpVal = 0;

    GASStringContext *psc = Env->GetSC();
    for (unsigned i = 0; i < FunctorArray.size(); i++)
    {
        GASObjectInterface *objA = a->ToObjectInterface(Env);
        GASObjectInterface *objB = b->ToObjectInterface(Env);
        if (objA && objB)
        {
            GASValue valA;
            GASValue valB;
            const GASString &fieldName = (*FieldArray)[i];
            if (objA->GetMemberRaw(psc, fieldName, &valA) && objB->GetMemberRaw(psc, fieldName, &valB))
            {
                cmpVal = FunctorArray[i].Compare(&valA, &valB);
                if (cmpVal)
                    return cmpVal;
            }
        }
    }
    return 0;
}

// FUNCTION: 0x009B79E0 GAlg::QuickSort<GArrayAdaptor<GASValue *>,GASArraySortFunctor>
template void GAlg::QuickSort<GArrayAdaptor<GASValue *>, GASArraySortFunctor>(GArrayAdaptor<GASValue *> &,
                                                                              GASArraySortFunctor, int);

// FUNCTION: 0x009B7C30 GAlg::QuickSort<GArrayAdaptor<GASValue *>,GASArraySortOnFunctor>
template void GAlg::QuickSort<GArrayAdaptor<GASValue *>, GASArraySortOnFunctor>(GArrayAdaptor<GASValue *> &,
                                                                                GASArraySortOnFunctor, int);

// FUNCTION: 0x009B7E90
template <> inline __declspec(noinline) void GASArrayObject::Sort<GASArraySortFunctor>(GASArraySortFunctor &sf)
{
    if (Elements.size() > 0)
    {
        GArrayAdaptor<GASValue *> a(&Elements[0], (UInt)Elements.size());
        GAlg::QuickSort(a, sf);
    }
}

inline GPtr<GASObject> GASEnvironment::OperatorNew(const GASString &className, int nargs, int argsTopOff)
{
    return *OperatorNew(GetGC()->pGlobal, className, nargs, argsTopOff);
}

// FUNCTION: 0x009B7EF0
template <> void GASArrayObject::Sort<GASArraySortOnFunctor>(GASArraySortOnFunctor &sf)
{
    if (Elements.size() > 0)
    {
        GArrayAdaptor<GASValue *> a(&Elements[0], (UInt)Elements.size());
        GAlg::QuickSort(a, sf);
    }
}

// FUNCTION: 0x009B7F60
void GASArrayProto::sort(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Array, "Array");
    GASArrayObject *array = static_cast<GASArrayObject *>(fn.ThisPtr);
    GASFunctionRef comparator;
    int flags = 0;
    if (fn.NArgs >= 1)
    {
        if (fn.Arg(0).IsFunction())
            comparator = fn.Arg(0).ToFunction(fn.Env);
        else
            flags = (int)fn.Arg(0).ToNumber(fn.Env);
    }
    if (comparator != NULL && fn.NArgs >= 2)
        flags = (int)fn.Arg(1).ToNumber(fn.Env);

    GPtr<GASArrayObject> sorted = NewArray(fn.Env, fn.Env->GetBuiltin(GASBuiltin_Array));
    if (!sorted)
        return;

    sorted->ShallowCopyFrom(*array);
    GASArraySortFunctor compare(sorted, flags, comparator, fn.Env, array->GetLogPtr());
    sorted->Sort(compare);
    if (flags & GASArrayObject::SortFlags_UniqueSort)
    {
        for (int i = 1; i < sorted->GetSize(); ++i)
        {
            if (compare.Compare(sorted->GetElementPtr(i - 1), sorted->GetElementPtr(i)) == 0)
            {
                fn.Result->SetInt(0);
                sorted->DetachAll();
                return;
            }
        }
    }
    if (flags & GASArrayObject::SortFlags_ReturnIndexedArray)
    {
        sorted->MakeDeepCopy();
        fn.Result->SetAsObject(sorted);
    }
    else
    {
        array->ShallowCopyFrom(*sorted);
        sorted->DetachAll();
        fn.Result->SetAsObject(array);
    }
}

// FUNCTION: 0x009B8160
void GASArrayProto::sortOn(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Array, "Array");
    GASArrayObject *pThis = (GASArrayObject *)fn.ThisPtr;
    GASSERT(pThis);

    GTL::garray_cc<GASString> fieldNames(fn.Env->GetBuiltin(GASBuiltin_empty_));
    GTL::garray<int> flagsArray;
    int flags = 0;

    if (fn.NArgs == 0)
    {
        fn.Result->SetUndefined();
        return;
    }

    GASString undefStr = fn.Env->GetBuiltin(GASBuiltin_undefined_);
    if (fn.NArgs >= 1)
    {
        GASObject *pObj = fn.Arg(0).ToObject(fn.Env);
        if (pObj && pObj->GetObjectType() == Object_Array)
        {
            GASArrayObject *pFieldArray = static_cast<GASArrayObject *>(pObj);
            for (int i = 0; i < pFieldArray->GetSize(); ++i)
            {
                GASValue *pVal = pFieldArray->GetElementPtr(i);
                fieldNames.push_back(pVal ? pVal->ToString(fn.Env) : undefStr);
            }
        }
        else
        {
            fieldNames.push_back(fn.Arg(0).ToString(fn.Env));
        }
    }

    for (int i = 0; i < (int)fieldNames.size(); ++i)
    {
        flagsArray.push_back(0);
    }

    if (fn.NArgs >= 2)
    {
        GASObject *pObj = fn.Arg(1).ToObject(fn.Env);
        if (pObj && pObj->GetObjectType() == Object_Array)
        {
            GASArrayObject *pFlagsArray = static_cast<GASArrayObject *>(pObj);
            for (int i = 0; i < pFlagsArray->GetSize() && i < (int)fieldNames.size(); ++i)
            {
                GASValue *pVal = pFlagsArray->GetElementPtr(i);
                if (pVal)
                    flagsArray[i] = (int)pVal->ToNumber(fn.Env);
            }
        }
        else
        {
            flags = (int)fn.Arg(1).ToNumber(fn.Env);
            for (int i = 0; i < (int)fieldNames.size(); ++i)
            {
                flagsArray[i] = flags;
            }
        }
    }

    GPtr<GASObject> pNewObj = fn.Env->OperatorNew(fn.Env->GetBuiltin(GASBuiltin_Array));
    if (pNewObj)
    {
        GASArrayObject *pNewArray = static_cast<GASArrayObject *>(pNewObj.GetPtr());
        pNewArray->ShallowCopyFrom(*pThis);
        GASArraySortOnFunctor sf(pNewArray, fieldNames, flagsArray, fn.Env, pThis->GetLogPtr());
        pNewArray->Sort(sf);

        if (flags & GASArrayObject::SortFlags_UniqueSort)
        {
            for (int i = 1; i < pNewArray->GetSize(); ++i)
            {
                if (sf.Compare(pNewArray->GetElementPtr(i - 1), pNewArray->GetElementPtr(i)) == 0)
                {
                    fn.Result->SetInt(0);
                    return;
                }
            }
        }

        if (flags & GASArrayObject::SortFlags_ReturnIndexedArray)
        {
            pNewArray->MakeDeepCopy();
            fn.Result->SetAsObject(pNewArray);
        }
        else
        {
            pThis->ShallowCopyFrom(*pNewArray);
            pNewArray->DetachAll();
            fn.Result->SetAsObject(pThis);
        }
    }
}

// FUNCTION: 0x009B8570
GASArrayObject::GASArrayObject(GASEnvironment *penv) : LogPtr(penv->GetLog())
{
    RecursionCount = 0;
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Array));
}

// FUNCTION: 0x009B8600
GASArrayObject::GASArrayObject(GASStringContext *psc) : LogPtr(0)
{
    RecursionCount = 0;
    Set__proto__(psc, psc->pContext->GetPrototype(GASBuiltin_Array));
}

// FUNCTION: 0x009B8670
GASArrayObject::GASArrayObject(GASStringContext *psc, GASObject *pprototype) : LogPtr(0)
{
    RecursionCount = 0;
    Set__proto__(psc, pprototype);
}

// FUNCTION: 0x009B86C0
GASArrayObject::~GASArrayObject()
{
    Resize(0);
}

// FUNCTION: 0x009B8740
void GASArrayCtorFunction::GlobalCtor(const GASFnCall &fn)
{
    GPtr<GASArrayObject> ao;
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_Array &&
        !fn.ThisPtr->IsBuiltinPrototype())
        ao = static_cast<GASArrayObject *>(fn.ThisPtr);
    else
        ao = *new GASArrayObject(fn.Env);
    ao->SetMember(fn.Env, fn.Env->GetBuiltin(GASBuiltin_length), GASValue(0), GASPropFlags::PropFlag_DontEnum);
    if (fn.NArgs != 0)
    {
        if (fn.NArgs == 1 && fn.Arg(0).IsNumber())
            ao->Resize((int)fn.Arg(0).ToNumber(fn.Env));
        else
            ao->InitArray(fn);
    }
    fn.Result->SetAsObject(ao.GetPtr());
}

// FUNCTION: 0x009B8860
void GASArrayProto::GlobalCtor(const GASFnCall &fn)
{
    GPtr<GASArrayObject> obj = *new GASArrayObject(fn.Env);
    obj->SetMember(fn.Env, fn.Env->GetBuiltin(GASBuiltin_length), GASValue(0), GASPropFlags::PropFlag_DontEnum);
    GASFunctionRef ctor = fn.Env->GetConstructor(GASBuiltin_Array);
    obj->Set_constructor(fn.Env->GetSC(), ctor);
    if (fn.NArgs != 0)
        obj->InitArray(fn);
    fn.Result->SetAsObject(obj.GetPtr());
}

// FUNCTION: 0x009B8C20 GASPrototype<GASArrayObject,GASEnvironment>::DoesImplement

// FUNCTION: 0x009B8E20
GASArrayProto::GASArrayProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASArrayObject>(psc, prototype, constructor)
{
    InitFunctionMembers(psc, g_gasArrayFunctionTable, prototype);
}

// FUNCTION: 0x009B8E70
GASArrayCtorFunction::GASArrayCtorFunction(GASStringContext *psc) : GASCFunctionObject(GlobalCtor)
{
    for (int i = 0; g_gasArraySortFlags[i].Name; i++)
        SetConstMemberRaw(psc, g_gasArraySortFlags[i].Name, GASValue(g_gasArraySortFlags[i].Number),
                          GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_DontEnum);
}

// FUNCTION: 0x009B8F80
GASObject *GASArrayCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASArrayObject(penv);
}

// FUNCTION: 0x009B8FB0
GASFunctionRef GASArrayCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASArrayCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASArrayProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_Array, proto);
    pgc->pGlobal->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_Array), GASValue(ctor));
    return ctor;
}

// FUNCTION: 0x009C3800 GASPrototype<GASArrayObject,GASEnvironment>::SetConstructor
template bool GASPrototype<GASArrayObject, GASEnvironment>::SetConstructor(GASStringContext *, const GASValue &);

// FUNCTION: 0x009B8980 GASPrototype<GASArrayObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x009B8A60 GASPrototype<GASArrayObject,GASEnvironment>::GetMemberRaw

// FUNCTION: 0x009B8CF0 GASPrototype<GASArrayObject,GASEnvironment>::AddInterface
