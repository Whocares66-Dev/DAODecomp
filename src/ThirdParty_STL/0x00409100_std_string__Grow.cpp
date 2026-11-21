// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00408650 std::string::assign cannot be right because the unmodified VC8 std::basic_string<char>::assign(size_type, char) compiles to identical bytes and calls std::basic_string<char>::_Chassign; 0x00408650 was already matched as _Chassign. Score 4, zero differing bytes; only the callee name differs.
#include <string>
// FUNCTION: 0x00409100 std::basic_string<char>::assign
template class std::basic_string<char>;
