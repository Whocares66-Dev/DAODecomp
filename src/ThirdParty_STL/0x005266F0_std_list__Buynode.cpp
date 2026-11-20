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

namespace GUI { struct AtlasEntry { int a, b, c, d, e; bool operator==(const AtlasEntry&) const { return false; } bool operator<(const AtlasEntry&) const { return false; } }; }

// FUNCTION: 0x005266F0 std::list::_Buynode
template class std::list<std::pair<const std::wstring, GUI::AtlasEntry> >;
