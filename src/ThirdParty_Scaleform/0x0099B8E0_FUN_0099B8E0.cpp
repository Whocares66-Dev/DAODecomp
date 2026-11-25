// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxObject.h"
// GASObject::WatchpointHash (GASStringHash<GASObject::Watchpoint>): removes a key ignoring case (remove_CaseInsensitive's call).
// The exe calls the entry's clear (0x009252B0) and copy constructor (0x0099B830) out of line here.
template<> void GTL::ghashset_entry<GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>, GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_hashf>::clear();
template<> GTL::ghashset_entry<GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>, GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_hashf>::ghashset_entry(const GTL::ghashset_entry<GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>, GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_hashf>&);
// FUNCTION: 0x0099B8E0 std::ghash_set::remove_alt
template void GASObject::WatchpointHash::container::remove_alt<GASString::NoCaseKey>(const GASString::NoCaseKey&);
