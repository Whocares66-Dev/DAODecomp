// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero byte differences. NAME: 0x00A4A220 std::_Uninit_fill_n cannot be right for this call because the real VC8 vector header emits vector<Elem>::_Ufill at this address; the identical code may be folded. Tried scalar and pointer elements, iterator settings, and four-byte structures with various copy, assignment, and destructor behaviors; a trivial four-byte struct matches all 372 bytes.
#include <vector>
struct Elem { int x; };
// FUNCTION: 0x007A7F90 std::vector<Elem>::_Insert_n
template class std::vector<Elem>;
