// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00556220 std::_Fill_n<unsigned short*,unsigned int,unsigned short> cannot be right because the unmodified VC8 std::vector<unsigned short>::_Insert_n calls its member std::vector<unsigned short>::_Ufill at both offsets +0xe0 and +0x170; the instantiated function matches all 457 bytes.
#include <vector>
// FUNCTION: 0x005564A0 std::vector<unsigned short>::_Insert_n
template class std::vector<unsigned short>;
