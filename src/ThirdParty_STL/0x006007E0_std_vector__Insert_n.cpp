#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
// Isolate the header's string layout declaration from the VC8 string typedef.
#define wstring StructReaderHeaderWstring
#include "Gff4/StructReader.h"
#undef wstring

namespace Gff4 {
inline bool operator==(const StructReader& a, const StructReader& b) {
    return a.image == b.image;
}
inline bool operator<(const StructReader& a, const StructReader& b) {
    return reinterpret_cast<int>(a.image) < reinterpret_cast<int>(b.image);
}
}
// FUNCTION: 0x006007E0 std::vector<Gff4::StructReader>::_Insert_n
template class std::vector<Gff4::StructReader >;
