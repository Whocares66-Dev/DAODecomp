// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero byte differences. NAME: 0x0087BBC0 std::_Uninitialized_fill_n and 0x0087BC00 std::_Destroy_range cannot be right because VC8 vector header emits std::vector<InputMapper::Entry>::_Ufill and _Destroy respectively at those calls. Explicit vector instantiation with a GS-visible wstring buffer matches all bytes.
#define wstring vc_wstring
#include <vector>
#undef wstring
#define STDWSTRING_GS_BUFFER
#include <StdWString.h>
namespace InputMapper { struct Entry { unsigned int word; unsigned int state; std::wstring text; bool ignoreModifiers; }; }
// Inserts copies of an input mapping entry into a vector.
// FUNCTION: 0x0087BD40 std::vector<InputMapper::Entry>::_Insert_n
template class std::vector<InputMapper::Entry>;
