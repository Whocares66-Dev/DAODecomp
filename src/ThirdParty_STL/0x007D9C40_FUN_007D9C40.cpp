#pragma inline_depth(255)
#include <map>
#include <string>
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
namespace GUI { struct PrintToLogWindowMessage { int data[15]; ~PrintToLogWindowMessage(); }; }
namespace EC { namespace Cutscene { namespace Actor { struct FollowerAniHackEntry { GUI::PrintToLogWindowMessage value; bool operator==(const FollowerAniHackEntry& o) const { return value.data[0] == o.value.data[0]; } bool operator<(const FollowerAniHackEntry& o) const { return value.data[0] < o.value.data[0]; } }; } } }
// Erases a tree node and rebalances the tree.
// FUNCTION: 0x007D9C40 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,EC::Cutscene::Actor::FollowerAniHackEntry>>::erase
template class std::_Tree<std::_Tmap_traits<std::wstring,EC::Cutscene::Actor::FollowerAniHackEntry,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,EC::Cutscene::Actor::FollowerAniHackEntry> >,false> >;
