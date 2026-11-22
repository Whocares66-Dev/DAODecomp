// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00A2DFA0 std::_Uninit_fill_n<unsigned char *> cannot be right because the unmodified VC8 std::vector<char>::_Insert_n compiles to identical 421 bytes and calls std::vector<char>::_Ufill at both references; the address is folded code.
#include <vector>
// FUNCTION: 0x00A2E0B0 std::vector<char>::_Insert_n
template class std::vector<char>;
