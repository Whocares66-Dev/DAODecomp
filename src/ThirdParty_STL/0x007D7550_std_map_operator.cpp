// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero differing bytes; reference names at +0x2f and +0x6f remain. NAME: 0x007D3730 std::map<std::wstring,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::lower_bound cannot be right because the real VC8 map operator[] calls std::_Tree::_Lbound. NAME: 0x004C2510 std::wstring::wstring(const std::wstring&) cannot be spelled as the emitted constructor name because std::wstring is a typedef of std::basic_string<wchar_t>; the real VC8 specialization emits std::basic_string<>::basic_string. Explicit specializations of the string copy constructor and destructor produced identical bytes.
#include <map>
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect {
struct ParameterValue { int a, b, c, d, e, f; };
} } } }
// FUNCTION: 0x007D7550 std::map<std::basic_string<wchar_t>,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::operator[]
template class std::map<std::wstring, EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>;

