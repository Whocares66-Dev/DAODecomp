// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x007CD580 std::_Tree<std::_Tmap_traits<std::wstring,EC::Cutscene::Actor::FollowerAniHackEntry>>::const_iterator::operator-- cannot be right because the VC8 STL implementation calls const_iterator::_Dec; all 420 bytes match, score 4 solely from this reference name. The already matched 0x007CD580 source also instantiates _Dec.
#include <map>
#include <string>
namespace EC { namespace Cutscene { namespace Actor { struct FollowerAniHackEntry { char data[60]; }; } } }
typedef std::map<std::wstring, EC::Cutscene::Actor::FollowerAniHackEntry> Map;
typedef std::pair<Map::iterator, bool> Result;
// FUNCTION: 0x007DED30 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,EC::Cutscene::Actor::FollowerAniHackEntry>>::insert
Result (Map::*insert_one)(const Map::value_type&) = &Map::insert;
