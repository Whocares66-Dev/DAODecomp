#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include <utility>

typedef std::pair<unsigned int, unsigned int> IdPair;

// FUNCTION: 0x0062A150 ECBase::ECDynArray<std::pair<unsigned int,unsigned int> >::IsEmpty
template bool ECBase::ECDynArray<IdPair>::IsEmpty();
