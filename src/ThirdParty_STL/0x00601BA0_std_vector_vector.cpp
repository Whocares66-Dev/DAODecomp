#include <vector>
// Isolate the legacy string declaration from the standard library typedef.
#define wstring Gff4HeaderWstring
#include "Gff4/StructReader.h"
#undef wstring
template<> void std::vector<Gff4::StructReader>::resize(unsigned int, Gff4::StructReader);
template<> void std::vector<Gff4::StructReader>::_Tidy();
static inline Gff4::StructReader MakeStructReader() {
    Gff4::StructReader reader;
    reader.image = 0;
    reader.imageSize = 0;
    reader.typeIndex = 0;
    reader.dataPtr = 0;
    return reader;
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};
// FUNCTION: 0x00601BA0
template<> ECDynArray<Gff4::StructReader>::ECDynArray(unsigned int count) {
    if (count > 0) resize(count, MakeStructReader());
}
}
