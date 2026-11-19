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

namespace EC { namespace Cutscene { namespace Actor { struct FollowerAniHackEntry { int d[5];  FollowerAniHackEntry& operator=(const FollowerAniHackEntry& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; d[4] = o.d[4]; return *this; } ~FollowerAniHackEntry() {} bool operator==(const FollowerAniHackEntry& o) const { return d[0] == o.d[0]; } bool operator<(const FollowerAniHackEntry& o) const { return d[0] < o.d[0]; } };  } } }
// FUNCTION: 0x007D4830 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,EC::Cutscene::Actor::FollowerAniHackEntry>>::find
template class std::_Tree<std::_Tmap_traits<std::wstring,EC::Cutscene::Actor::FollowerAniHackEntry,std::less<std::wstring >,std::allocator<std::pair<const std::wstring,EC::Cutscene::Actor::FollowerAniHackEntry > >,false > >;
