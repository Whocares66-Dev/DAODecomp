// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxValue.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x00920440 GASObject::Set__proto__
#pragma inline_depth(0)
void EmitGASObject_SetPrototype(GASObject* object, GASStringContext* context, GASObject* prototype)
{
    object->GASObject::Set__proto__(context, prototype);
}
#pragma inline_depth()

// FUNCTION: 0x00920690
bool GASObject::DoesImplement(GASEnvironment*, const GASObject* rototypeArg) const
{
    return this == rototypeArg;
}

// From src/ThirdParty_Scaleform/0x00924F90_FUN_00924F90.cpp
// FUNCTION: 0x00924F90 std::ghash_set::clear
template void GASObject::MemberHash::container::clear();

// From src/ThirdParty_Scaleform/0x00926390_FUN_00926390.cpp
// FUNCTION: 0x00926390 std::ghash_set::clear
template void GASObject::WatchpointHash::container::clear();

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
