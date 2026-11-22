// Keep the VC8 string typedef distinct from the verified resource string.
#define wstring VC8WString
#include <vector>
#undef wstring
#include "Resources.h"  // verified class header (tools/adopt.py)
struct Elem12 { int unk0; Resources resources; bool unk8; };
// FUNCTION: 0x004E4470 std::_Uninit_copy
template Elem12* std::_Uninit_copy(Elem12*, Elem12*, Elem12*, std::allocator<Elem12>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
