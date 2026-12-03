#pragma once
#include <utility>

// A queued ability: (ability id, id of the object that supplied it). The exe's element type is
// std::pair<unsigned int, unsigned int> (ECDynArray<std::pair<unsigned int,unsigned int>>::IndexOf 0x0062B140);
// CCCreatureStats::RefreshQueuedAbilities fills both words before appending the entry.
typedef std::pair<unsigned int, unsigned int> Elem8;
