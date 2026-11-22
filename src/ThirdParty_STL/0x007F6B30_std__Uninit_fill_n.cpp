// This instantiation has no exception-unwind cleanup in the original binary.
#define _HAS_EXCEPTIONS 0
#include <memory>
#include "MapLocationConnection.h"  // verified class header (tools/adopt.py)

namespace std {
template<> inline void _Construct(MapLocationConnection* dest, const MapLocationConnection& value)
{
    if (dest != 0)
        dest->MapLocationConnection::MapLocationConnection(value);
}
}
// FUNCTION: 0x007F6B30 std::_Uninit_fill_n
template void std::_Uninit_fill_n(MapLocationConnection*, unsigned int, const MapLocationConnection&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
