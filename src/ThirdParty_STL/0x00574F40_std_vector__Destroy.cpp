// Keep the library's unused wide-string typedef distinct from Resources.h's layout.
#define wstring stl_wstring
#include <vector>
#undef wstring
#include "Resources.h"

struct Elem4 { int value; ~Elem4() { ((Resources*)this)->Release(); } };
// FUNCTION: 0x00574F40 std::vector<Elem4>::_Destroy
template class std::vector<Elem4>;
