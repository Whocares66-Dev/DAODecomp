// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxDate.h"

// FUNCTION: 0x009C0BF0
const char *GASDate::GetTextValue(GASEnvironment *) const
{
    return "Date";
}

// FUNCTION: 0x009C2C90 GASDate::commonInit
void GASDate::commonInit(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Date));
}

// FUNCTION: 0x009C2CE0 GASDate::GetObjectType
#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASDateGetObjectType(const GASDate *p)
{
    return p->GASDate::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x009C2CF0
GASDate::GASDate(GASEnvironment *env)
{
    commonInit(env);
}
