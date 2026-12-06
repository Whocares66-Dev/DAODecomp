#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"

class ArmyInfo;

// FUNCTION: 0x006FC420 ECBase::ECDynArray<ArmyInfo* >::operator[]
template __declspec(noinline) ArmyInfo *&ECBase::ECDynArray<ArmyInfo *>::operator[](unsigned int);
