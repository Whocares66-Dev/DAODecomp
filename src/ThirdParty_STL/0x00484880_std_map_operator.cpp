// best attempt, score 8 (0 = match), GPT-6.1 Sol (Codex): Score 8: all 236 bytes and EH match, only constructor name checks fail at +0x68 and +0x81. Explicit specialization declarations for real std::basic_string wchar_t default/copy constructors and destructor suppress string inlining while preserving tree inlining. Tested typedef qualification, noinline, member-only instantiation, inline depths 0-9, specialization subsets and include order. NAME: 0x004C0D90 std::wstring::wstring and 0x004C2510 std::wstring::wstring(const std::wstring&) cannot be right as mangled names because wstring is a typedef of basic_string<wchar_t>; VC8 rejects wstring::wstring declarations, while wstring::basic_string emits basic_string::basic_string. Checker normalization expands the class typedef but leaves constructor wstring unchanged. Reported 61-byte range is extended correctly to 236 by checker.
#include <string>
namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::basic_string(const basic_string&);
template<> basic_string<wchar_t>::~basic_string();
}
#include <map>
// FUNCTION: 0x00484880 std::map<int,std::basic_string<wchar_t>>::operator[]
template class std::map<int, std::wstring>;
