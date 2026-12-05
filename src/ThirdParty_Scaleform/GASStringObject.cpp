// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStringObject.h"

// FUNCTION: 0x009B41D0
const char *GASStringObject::GetTextValue(GASEnvironment *) const
{
    return Value.ToCStr();
}

// FUNCTION: 0x009B4280
void GASStringObject::SetValue(GASEnvironment *env, const GASValue &value)
{
    GASString text = value.ToString(env, -1);
    Value = text.ToCStr();
}

// FUNCTION: 0x009B42D0
GASValue GASStringObject::GetValue() const
{
    return GASValue(Value);
}

// FUNCTION: 0x009B5660 GASStringObject::~GASStringObject

// The length of the string unless the object carries a length member of its own.
// FUNCTION: 0x009B41E0
bool GASStringObject::GetMemberRaw(GASStringContext *psc, const GASString &name, GASValue *val)
{
    if (psc->GetBuiltin(GASBuiltin_length).CompareBuiltIn_CaseCheck(name, psc->IsCaseSensitive()))
    {
        if (!GASObject::GetMemberRaw(psc, name, val) || !val->IsSet())
            val->SetInt(Value.GetLength());
        return true;
    }
    if (GASObject::GetMemberRaw(psc, name, val))
        return true;
    return false;
}

// FUNCTION: 0x009B4C10
void GASStringObject::commonInit(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_String));
}

// FUNCTION: 0x009B56C0
GASStringObject::GASStringObject(GASEnvironment *env) : GASObject(), Value(env->GetBuiltin(GASBuiltin_empty_))
{
    commonInit(env);
}
