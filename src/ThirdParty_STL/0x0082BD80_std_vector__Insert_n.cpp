// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x008275C0 std::vector<bool>::_Insert_n cannot be right because the actual VC8 vector header names the called function std::vector<bool>::_Insert_x; explicit instantiation produces 0 byte differences and this sole reference-name mismatch.
#include <vector>
// FUNCTION: 0x0082BD80 std::vector<bool>::_Insert_n
template class std::vector<bool>;
