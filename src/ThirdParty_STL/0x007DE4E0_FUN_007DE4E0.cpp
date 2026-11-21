// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, 0 bytes differ across all 201 bytes including the second range. NAME: 0x007CD610 std::_Tree<std::_Tmap_traits<std::wstring,EC::Cutscene::Actor::FollowerAniHackEntry>>::const_iterator::operator++ cannot be right because the VC8 header emits a call to const_iterator::_Inc at +0x99; the previously matched 0x007CD610 source explicitly instantiates _Inc.
#include <map>
#include <string>
#include <vector>
namespace EC { namespace Cutscene { namespace Actor {
struct FollowerAniHackEntry {
    std::wstring name;
    std::vector<std::wstring> first;
    std::vector<std::wstring> second;
    bool operator==(const FollowerAniHackEntry& o) const { return name == o.name; }
    bool operator<(const FollowerAniHackEntry& o) const { return name < o.name; }
};
}}}
// Erases a range of entries from the tree.
// FUNCTION: 0x007DE4E0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,EC::Cutscene::Actor::FollowerAniHackEntry>>::erase
template class std::map<std::wstring, EC::Cutscene::Actor::FollowerAniHackEntry>;
template class std::_Tree<std::_Tmap_traits<std::wstring, EC::Cutscene::Actor::FollowerAniHackEntry, std::less<std::wstring>, std::allocator<std::pair<const std::wstring, EC::Cutscene::Actor::FollowerAniHackEntry> >, false> >;
