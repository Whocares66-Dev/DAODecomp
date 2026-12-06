#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "CreatureProperty.h"

// FUNCTION: 0x00795B40 ECBase::ECDynArray<unsigned short>::IsEmpty
template bool ECBase::ECDynArray<unsigned short>::IsEmpty();

// FUNCTION: 0x00796940 ECBase::ECDynArray<CreatureProperty *>::DeleteAllVirtual
template void ECBase::ECDynArray<CreatureProperty *>::DeleteAllVirtual(unsigned char);
