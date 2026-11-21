// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00408650 std::string::assign cannot be right because the VC8 string header instantiation emits std::basic_string<char>::_Chassign at that call; all 253 bytes match. The target is std::basic_string<char>::insert(unsigned int, unsigned int, char), not wstring::append.
#include <string>
// FUNCTION: 0x00408BD0 std::basic_string<char>::insert
template class std::basic_string<char>;
