// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxValue.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x00920690
bool GASObject::DoesImplement(GASEnvironment*, const GASObject* rototypeArg) const
{
    return this == rototypeArg;
}

// FUNCTION: 0x0099BE70
void GASObject::VisitMembers(GASStringContext *psc, MemberVisitor *pvisitor, UInt visitFlags) const
{
    for (MemberHash::const_iterator it = Members.begin(); !it.is_end(); ++it)
    {
        GASPropFlags flags = it->second.GetMemberFlags();
        if (!flags.GetDontEnum() || (visitFlags & VisitMember_DontEnum))
        {
            if (it->second.GetMemberValue().IsSet())
            {
                pvisitor->Visit(it->first, it->second.GetMemberValue(), flags.GetFlags());
            }
            else
            {
                GASValue val;
                const_cast<GASObject*>(this)->GetMemberRaw(psc, it->first, &val);
                pvisitor->Visit(it->first, val, flags.GetFlags());
            }
        }
    }

    if ((visitFlags & VisitMember_Prototype) && pProto)
        pProto->VisitMembers(psc, pvisitor, visitFlags);
}
