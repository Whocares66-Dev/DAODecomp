#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"

// The array's resize(count) out of line: the pad value is an attribute built on an empty string (0x004C0D90), handed to
// the vector's resize(count, value) 0x005E0920. The address library calls it ECDynArray<...>::resize; a resize of
// ECDynArray's own would hide the vector's two-argument one, so it is the vector's.
// FUNCTION: 0x005E1070 std::vector<SmartData::Attribute<ECBase::ECString>>::resize
template void std::vector<SmartData::Attribute<ECBase::ECString>>::resize(size_type count);
