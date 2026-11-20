// Candidate for 0x005FE9A0 std::_Tree<?>::_Erase. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

// FUNCTION: 0x005FE9A0 std::_Tree<std::_Tset_traits<int>>::_Erase
template class std::set<int>;
