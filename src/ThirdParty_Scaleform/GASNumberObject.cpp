// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxNumber.h"

// FUNCTION: 0x009B2C60
void GASNumberObject::SetValue(GASEnvironment *env, const GASValue &value)
{
    Value = value.ToNumber(env);
}

// FUNCTION: 0x009B2C80
GASValue GASNumberObject::GetValue() const
{
    return GASValue(Value);
}

// FUNCTION: 0x009B3200
const char *GASNumberObject::GetTextValue(GASEnvironment *) const
{
    return ToString(StringValue, 10);
}

// FUNCTION: 0x009B3230 GASNumberObject::~GASNumberObject

// FUNCTION: 0x009B2FA0
void GASNumberObject::CommonInit(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Number));
}

// FUNCTION: 0x009B2FF0
const char *GASNumberObject::ToString(GFxString &destStr, int radix) const
{
    return GASNumberUtil::ToString(Value, destStr, radix);
}

// FUNCTION: 0x009B32A0
GASNumberObject::GASNumberObject(GASEnvironment *env) : GASObject(), Value(0)
{
    CommonInit(env);
}
