// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; reference at +0x67 only. Explicit specialization of the real VC8 basic_string copy constructor makes the node constructor inline and produces identical bytes. Multiple equivalent typedef and pragma spellings retain the same name mismatch. NAME: 0x004C2510 std::wstring::wstring(const std::wstring&) cannot be right as a linker-level class name because std::wstring is a typedef of std::basic_string<wchar_t> and its constructor is necessarily mangled as basic_string; the checker reports the correct address but rejects the real SDK name.
#include <map>
#include <string>
struct HCURSOR__;
namespace std { template<> basic_string<wchar_t>::basic_string(const basic_string<wchar_t>&); }
// FUNCTION: 0x004144F0 std::_Tree::_Buynode
template class std::map<std::wstring, HCURSOR__*>;
