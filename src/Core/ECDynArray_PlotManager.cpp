#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "Resources.h"

template <> void std::vector<Resources>::resize(size_type, Resources);

// FUNCTION: 0x0075D700 ECBase::ECDynArray<Resources >::Clear
template void ECBase::ECDynArray<Resources>::Clear(bool);
