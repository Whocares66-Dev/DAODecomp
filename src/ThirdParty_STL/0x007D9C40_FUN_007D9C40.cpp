#pragma inline_depth(255)
#define wstring VC8_wstring
#include <map>
#include <string>
#include <vector>
#undef wstring
#include "GUI/PrintToLogWindowMessage.h"  // verified class header (tools/adopt.py)
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
namespace std { template<> vector<basic_string<wchar_t> >::~vector(); }
namespace EC { namespace Cutscene { namespace Actor {
struct FollowerAniHackEntry {
    std::basic_string<wchar_t> name;
    std::vector<std::basic_string<wchar_t> > first;
    std::vector<std::basic_string<wchar_t> > second;
    bool operator==(const FollowerAniHackEntry& o) const { return name == o.name; }
    bool operator<(const FollowerAniHackEntry& o) const { return name < o.name; }
};
}}}
// Erases a tree node and rebalances the tree.
// FUNCTION: 0x007D9C40 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,EC::Cutscene::Actor::FollowerAniHackEntry>>::erase
template class std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,EC::Cutscene::Actor::FollowerAniHackEntry,std::less<std::basic_string<wchar_t>>,std::allocator<std::pair<const std::basic_string<wchar_t>,EC::Cutscene::Actor::FollowerAniHackEntry> >,false> >;
