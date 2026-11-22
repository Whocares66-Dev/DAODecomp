#include <vector>
// Isolate the header's legacy string declaration from the STL string typedef.
#define wstring StructReaderHeaderWString
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef wstring

// These members are emitted separately in the executable.
template<> void std::vector<Gff4::StructReader>::resize(unsigned int, Gff4::StructReader);
template<> void std::vector<Gff4::StructReader>::_Tidy();

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};

// The empty-vector initialization followed by resize is the ECDynArray wrapper
// also matched at 0x007B76A0, rather than the VC8 vector count constructor.
// FUNCTION: 0x004EC630
template<> ECDynArray<Gff4::StructReader>::ECDynArray(unsigned int count)
{
    if (count > 0) {
        Gff4::StructReader value;
        value.image = 0;
        value.imageSize = 0;
        value.dataPtr = 0;
        resize(count, value);
    }
}
}
