// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxValue.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxAction.h"

typedef GASObject::WatchpointHash::container WatchpointHashContainer;
typedef GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor> WatchpointHashNode;
template<> void GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::operator=(const GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_ref&);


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

// FUNCTION: 0x00984160 std::ghash_set<GASMember>::find_index_core<GASString::RawCompareKey>
template ptrdiff_t GASStringHash<GASMember>::container::find_index_core<GASString::RawCompareKey>(const GASString::RawCompareKey&, size_t) const;

// FUNCTION: 0x00984D40 std::ghash<GASMember>::get_alt<GASString::RawCompareKey>
template bool GTL::ghash<GASString, GASMember, GASStringHashFunctor, GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>, GTL::ghashset_entry<GASString, GASStringHashFunctor> >::get_alt<GASString::RawCompareKey>(const GASString::RawCompareKey&, GASMember*) const;

// FUNCTION: 0x0099B7F0 std::ghash_set::begin
template GASObject::MemberHash::container::iterator GASObject::MemberHash::container::begin();

// FUNCTION: 0x0099B870 std::ghash_set::find_index_core
template ptrdiff_t GASObject::MemberHash::container::find_index_core<GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::node_ref&, size_t) const;

// FUNCTION: 0x0099B8E0 std::ghash_set::remove_alt
template void GASObject::WatchpointHash::container::remove_alt<GASString::NoCaseKey>(const GASString::NoCaseKey&);

// FUNCTION: 0x0099B9D0 std::ghash_set::find_index_core
template ptrdiff_t GASObject::WatchpointHash::container::find_index_core<GASString>(const GASString&, size_t) const;

// FUNCTION: 0x0099BA40 std::ghash_set::find_index_core
template ptrdiff_t GASObject::MemberHash::container::find_index_core<GASString::NoCaseKey>(const GASString::NoCaseKey&, size_t) const;

// FUNCTION: 0x0099BC40 std::ghash_set::remove_alt
template void GASObject::WatchpointHash::container::remove_alt<GASString>(const GASString&);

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

// FUNCTION: 0x0099C290 std::ghash::get_alt
template bool GTL::ghash_uncached<GASString, GASMember, GASStringHashFunctor>::base_class::get_alt<GASString::NoCaseKey>(const GASString::NoCaseKey&, GASMember*) const;

// FUNCTION: 0x0099C470 std::ghash_set::add
template void WatchpointHashContainer::add<WatchpointHashNode>(const WatchpointHashNode&, size_t);

// FUNCTION: 0x0099C9C0 std::ghash_set::set
template void GASObject::MemberHash::container::set<GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::node_ref&);

// FUNCTION: 0x0099CA40 std::ghash_set::add
template void GASObject::WatchpointHash::container::add<GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_ref&, size_t);
