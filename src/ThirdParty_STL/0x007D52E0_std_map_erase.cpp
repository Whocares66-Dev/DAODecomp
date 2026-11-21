// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x007CEB10 std::_Tree<std::_Tmap_traits<std::wstring,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>>::const_iterator::operator++ cannot be right because the actual VC8 STL erase calls const_iterator::_Inc; all 201 bytes match and only this reference name differs (score 4).
#include <map>
#include <string>
namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect { struct ParameterValue { int value; }; } } } }
typedef EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue Value;
// FUNCTION: 0x007D52E0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>>::erase
template class std::map<std::wstring, Value>; template class std::_Tree<std::_Tmap_traits<std::wstring,Value,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,Value> >,false> >;
