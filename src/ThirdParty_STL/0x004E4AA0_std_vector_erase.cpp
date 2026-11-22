#define wstring VCWString
#include <vector>
#undef wstring
#define STDWSTRING_GS_BUFFER
#include "LocString.h"

// Keep the verified talk-table container separate from the native STL container.
namespace TlkStd { using namespace std; }
#define std TlkStd
#include "CTlkTable.h"
#undef std

// Resources.h also carries independent legacy string and dependency declarations.
#define std ResourceStd
#define Stub ResourceHeaderStub
#define ECString ResourceHeaderECString
#define Resources ResourceHeaderResources
#include "Resources.h"
#undef Resources
#undef ECString
#undef Stub
#undef std

namespace std {
template<> CTlkTable::TlkEntry* _Copy_opt<CTlkTable::TlkEntry*, CTlkTable::TlkEntry*, forward_iterator_tag>(CTlkTable::TlkEntry*, CTlkTable::TlkEntry*, CTlkTable::TlkEntry*, forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
}
// FUNCTION: 0x004E4AA0 std::vector<CTlkTable::TlkEntry>::erase
template class std::vector<CTlkTable::TlkEntry>;
