// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxArray.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxLog.h"
#include "gfx/GContainers.h"

#include <stdlib.h>
#include <ctype.h>
// FUNCTION: 0x009B5D70
GASRecursionGuard::GASRecursionGuard(const GASArrayObject *pThis) : ThisPtr(pThis)
{
    ThisPtr->CallProlog();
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

// FUNCTION: 0x009B5ED0
void GASArrayObject::MakeDeepCopy()
{
    for (UPInt i = 0; i < Elements.size(); ++i)
    {
        if (Elements[i])
            Elements[i] = new GASValue(*Elements[i]);
    }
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

// FUNCTION: 0x009B6640
const char *GASArrayObject::GetTextValue(GASEnvironment *pEnv) const
{
    GASRecursionGuard rg(this);
    if (RecursionLimitReached())
        return "";
    return JoinToString(pEnv, ",");
}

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
