// StructReader.h owns the legacy std::wstring declaration. Keep the unused
// VC8 wide-string typedef distinct while loading the vector implementation.
#define wstring vc8_wstring
#include <vector>
#undef wstring
#include "Gff4/StructReader.h"

// FUNCTION: 0x00601740 std::vector<Gff4::StructReader>::push_back
template class std::vector<Gff4::StructReader >;
