// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00406600 std::wstring::_Substr cannot be right because the real VC8 header calls std::basic_string<wchar_t>::assign(const basic_string&, unsigned int, unsigned int), already matched at that address; 0 bytes differ.
#include <string>
// FUNCTION: 0x004066F0 std::basic_string<wchar_t>::assign
template class std::basic_string<wchar_t>;
