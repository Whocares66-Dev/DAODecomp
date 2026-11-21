// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero differing bytes across all 420 bytes. NAME: 0x007CD6A0 std::_Tree<std::_Tmap_traits<std::wstring,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>>::const_iterator::operator-- cannot be right because the actual VC8 STL insert calls const_iterator::_Dec, and the previously matched 0x007CD6A0 uses the real header and identifies that function as _Dec.
#include <map>
#include <string>
namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect {
struct ParameterValue { char data[24]; };
}}}}
typedef std::map<std::wstring, EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> Map;
typedef std::pair<Map::iterator, bool> Result;
// FUNCTION: 0x007D6630 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>>::insert
Result (Map::*insert_one)(const Map::value_type&) = &Map::insert;
