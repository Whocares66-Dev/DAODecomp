// Keep the compiler STL available for this explicit instantiation. CTlkTable's
// vector facade has the same layout but belongs to a separate declaration scope.
#define wstring VCWString
#include <vector>
#undef wstring
#include <windows.h>
#define STDWSTRING_GS_BUFFER
#include <LocString.h>
namespace CTlkStd {
using std::wstring;
using std::allocator;
using std::_Vector_iterator;
using std::_Container_base;
}
#define std CTlkStd
#include "CTlkTable.h"
#undef std
namespace ResourceDeclarations {
#include "Resources.h"
}
namespace std { template<> CTlkTable::TlkEntry* _Copy_opt<CTlkTable::TlkEntry*, CTlkTable::TlkEntry*, forward_iterator_tag>(CTlkTable::TlkEntry*, CTlkTable::TlkEntry*, CTlkTable::TlkEntry*, forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag); }
// FUNCTION: 0x004E5400 std::vector<CTlkTable::TlkEntry>::operator=
template class std::vector<CTlkTable::TlkEntry>;
