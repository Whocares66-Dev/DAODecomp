// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxValue.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x009C7860
bool GASObject::GetMember(GASEnvironment *penv, const GASString &name, GASValue *val)
{
    return GetMemberRaw(penv->GetSC(), name, val);
}
