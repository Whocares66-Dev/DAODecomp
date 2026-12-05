// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxBoolean.h"

// FUNCTION: 0x009B9170
const char *GASBooleanObject::GetTextValue(GASEnvironment *) const
{
    return Value ? "true" : "false";
}

// FUNCTION: 0x009B9190
void GASBooleanObject::SetValue(GASEnvironment *env, const GASValue &value)
{
    Value = value.ToBool(env);
}

// FUNCTION: 0x009B91B0
GASValue GASBooleanObject::GetValue() const
{
    return GASValue(Value);
}

// FUNCTION: 0x009B93E0
void GASBooleanObject::CommonInit(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Boolean));
}

// FUNCTION: 0x009B9450
GASBooleanObject::GASBooleanObject(GASEnvironment *env) : Value(false)
{
    CommonInit(env);
}
