// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxValue.h"
#include "gfx/GFxObject.h"

#pragma inline_depth(0)
GASObject::MemberHash::iterator EmitGASMemberFindCaseCheck(GASObject::MemberHash *h, const GASString &k, bool cs)
{
    return h->find_CaseCheck(k, cs);
}
#pragma inline_depth()

// FUNCTION: 0x00938E40 GASStringHash<GASMember>::find_CaseCheck
