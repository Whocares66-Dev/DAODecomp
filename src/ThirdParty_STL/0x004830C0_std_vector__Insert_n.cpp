// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00A2DFA0 std::_Uninit_fill_n<unsigned char *> cannot be right because the unmodified VC8 std::vector<char>::_Insert_n calls its member std::vector<char>::_Ufill at both offsets +0xCC and +0x14B; generated function matches all 421 bytes. Score 8, two reference name problems; real header explicit instantiation yields byte-identical code.
#include <vector>
// FUNCTION: 0x004830C0 std::vector<char>::_Insert_n
template class std::vector<char>;
