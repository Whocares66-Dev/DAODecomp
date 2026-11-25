// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxObject.h"
// GASObject::WatchpointHash (GASStringHash<GASObject::Watchpoint>): inserts a key and value with their hash.
// The exe calls the node's assignment (0x0099B710) and the entry's copy constructor (0x0099B830) out of line here.
template<> void GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::operator=(const GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_ref&);
template<> GTL::ghashset_entry<GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>, GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_hashf>::ghashset_entry(const GTL::ghashset_entry<GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>, GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_hashf>&);
// FUNCTION: 0x0099CA40 std::ghash_set::add
template void GASObject::WatchpointHash::container::add<GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_ref&, size_t);
