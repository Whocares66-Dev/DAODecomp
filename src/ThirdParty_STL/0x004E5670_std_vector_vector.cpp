#define wstring NativeWString
#include <vector>
#undef wstring

// Isolate the table header's legacy STL declarations from the native vector.
namespace TlkStd { using namespace std; }
#define std TlkStd
#define ECDynArray TlkDynArray
#define Resources TlkResources
#define Stub TlkStub
#define ECString TlkECString
#include "CTlkTable.h"
#undef ECString
#undef Stub
#undef Resources
#undef ECDynArray
#undef std

#define wstring ResourceWString
#include "Resources.h"
#undef wstring

namespace std {
template<> void vector<CTlkTable::TlkEntry>::resize(unsigned int, CTlkTable::TlkEntry);
template<> void vector<CTlkTable::TlkEntry>::_Tidy();
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};
}
// A derived count constructor is tested because the original constructs an empty
// vector base before conditionally resizing; the supplied std constructor does not.
// FUNCTION: 0x004E5670
ECBase::ECDynArray<CTlkTable::TlkEntry>::ECDynArray(unsigned int count) {
    if (count > 0) resize(count, CTlkTable::TlkEntry());
}
