#include "CCCreature.h"

// out of line in the exe (0x006318E0, std::set<unsigned int>::clear)
template<> void std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> >::clear();

// FUNCTION: 0x006B8D20
void CCCreature::ForScript_ClearPerceptionList()
{
    perceivedIds.set.clear();
    pendingHostilityChanged.FUN_005198D0(false);
}
