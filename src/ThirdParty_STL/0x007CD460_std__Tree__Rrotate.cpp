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

namespace EC { namespace Cutscene { namespace Actor { struct FollowerAniHackEntry { int d[15];   bool operator==(const FollowerAniHackEntry& o) const { return d[0] == o.d[0]; } bool operator<(const FollowerAniHackEntry& o) const { return d[0] < o.d[0]; } };  } } }
// FUNCTION: 0x007CD460 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,EC::Cutscene::Actor::FollowerAniHackEntry>>::_Rrotate
template class std::_Tree<std::_Tmap_traits<std::wstring,EC::Cutscene::Actor::FollowerAniHackEntry,std::less<std::wstring >,std::allocator<std::pair<const std::wstring,EC::Cutscene::Actor::FollowerAniHackEntry > >,false > >;
