// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): Score 4, 0 bytes differ: all 145 bytes and EH code match. Declaring the real std::basic_string<wchar_t> copy-constructor specialization without a body before including map lets VC8 inline the node constructor, improving score 46 to 4 on check 2. Checks 3-25 varied include sets, full template arguments, typedef spelling, injected class name, named parameter, and noinline declaration; all remained byte-identical with one name rejection. NAME: 0x004C2510 std::wstring::wstring(const std::wstring&) cannot be right as a literal compiler member name because std::wstring is a typedef for std::basic_string<wchar_t>; the checker normalizes the owner alias but not constructor member wstring, incorrectly rejecting std::basic_string<>::basic_string. No source register or instruction differences remain.
#include <string>
namespace std {
template<> basic_string<wchar_t>::basic_string(const basic_string<wchar_t>&);
}
#include <map>
// FUNCTION: 0x00880E60 std::_Tree<std::_Tmap_traits<int,std::basic_string<wchar_t>>>::_Buynode
template class std::_Tree<std::_Tmap_traits<int,std::wstring,std::less<int>,std::allocator<std::pair<const int,std::wstring> >,false> >;
