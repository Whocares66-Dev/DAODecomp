#include <vector>
// Isolate the legacy string companion from the STL wstring typedef.
#define wstring StructReaderWString
#include "Gff4/StructReader.h"
#undef wstring

namespace Gff4 {
inline bool operator==(const StructReader& a, const StructReader& b) { return a.image == b.image; }
inline bool operator<(const StructReader& a, const StructReader& b) { return a.image < b.image; }
}
// FUNCTION: 0x006014D0 std::vector<Gff4::StructReader>::resize
template class std::vector<Gff4::StructReader >;

