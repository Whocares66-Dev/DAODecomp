#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include <utility>

typedef std::pair<ECBase::ECString, ECBase::ECString> StringPair;

// FUNCTION: 0x005B81E0 ECBase::ECDynArray<std::pair<ECBase::ECString,ECBase::ECString> >::RemoveAt
template void ECBase::ECDynArray<StringPair>::RemoveAt(unsigned int);
