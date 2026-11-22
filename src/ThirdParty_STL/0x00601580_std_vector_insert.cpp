// Keep the VC8 typedef separate from the verified header's std::wstring.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "Gff4/StructReader.h"

namespace Gff4 {
inline bool operator==(const StructReader& a, const StructReader& b) {
    return reinterpret_cast<int>(a.image) == reinterpret_cast<int>(b.image);
}
inline bool operator<(const StructReader& a, const StructReader& b) {
    return reinterpret_cast<int>(a.image) < reinterpret_cast<int>(b.image);
}
}
// FUNCTION: 0x00601580 std::vector<Gff4::StructReader>::insert
template class std::vector<Gff4::StructReader >;

