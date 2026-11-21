// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x004C2510 std::wstring::wstring(const std::wstring&) cannot be right because wstring is a typedef of std::basic_string<wchar_t> and the real VC8 header emits std::basic_string<>::basic_string. All 151 bytes match; score 4 is solely the constructor name reference.
#pragma inline_depth(4)
#include <map>
#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::basic_string(const basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >&); }
struct V { int a, b; };
// FUNCTION: 0x005E5380 std::_Tree::_Buynode
template class std::map<std::wstring, V>;
