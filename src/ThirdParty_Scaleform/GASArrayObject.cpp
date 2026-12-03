// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxArray.h"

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
