// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00401590 std::string::_Substr cannot be right because the unmodified VC8 stdexcept and xstring headers produce byte-identical runtime_error constructor calling std::basic_string<char>::assign; 0 bytes differ, score 4 due solely to this reference name.
#include <stdexcept>
// FUNCTION: 0x00406D50 std::runtime_error::runtime_error
void build(void* p, const std::string& s) { new (p) std::runtime_error(s); }
