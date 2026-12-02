#include "CombatAnimPicker.h"

typedef std::map<unsigned int, std::pair<unsigned int, unsigned int> > CombatPickMap;
// out of line in the exe: the tree's erase(first, last) 0x007A7EC0
template __declspec(noinline)
CombatPickMap::_Mybase::iterator CombatPickMap::_Mybase::erase(CombatPickMap::_Mybase::iterator first,
                                                               CombatPickMap::_Mybase::iterator last);

// FUNCTION: 0x007AAA50
CombatAnimPicker::CombatAnimPicker() : lastPickByAttacker(std::pair<unsigned int, unsigned int>())
{
}

// FUNCTION: 0x007AAAD0
CombatAnimPicker::~CombatAnimPicker()
{
}
