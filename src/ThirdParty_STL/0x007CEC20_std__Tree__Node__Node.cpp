// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): Score 4: all 101 bytes identical, first difference none; only reference-name rejection at +0x24. Real VC8 map/string headers, inline_depth(1), forceinline ParameterValue copy constructor using implicit assignment (*this = o) produce exact bytes. Aggregate copy kept pair out of line (score 45); member initializer copy with depth 1 produced 95 bytes (score 53); assignment copy produced 101 exact bytes. NAME: 0x004C2510 std::wstring::wstring(const std::wstring&) cannot be right because wstring is the real VC8 typedef of basic_string<wchar_t>; its constructor demangles as std::basic_string<>::basic_string. daodb normalizes the class alias but not the constructor basename. Packet target also names _Tree while real headers emit _Tree_nod. Per AGENTS zero-byte NAME rule, stopped rather than fake a standard class or constructor name.
#pragma inline_depth(1)
#include <map>
#include <string>
namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect {
struct ParameterValue {
    int unk0, unk4, unk8, unkC, unk10, unk14;
    ParameterValue() {}
    __forceinline ParameterValue(const ParameterValue& o) { *this = o; }
};
} } } }
// FUNCTION: 0x007CEC20 std::_Tree_nod<std::_Tmap_traits<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue,std::less<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > >,std::allocator<std::pair<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > const ,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >,0> >::_Node::_Node
template class std::_Tree<std::_Tmap_traits<std::wstring,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >,false> >;


