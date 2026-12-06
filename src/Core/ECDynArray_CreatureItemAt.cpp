#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"

class CCCreature;
class CCItem;

// FUNCTION: 0x0062F560 ECBase::ECDynArray<CCCreature* >::operator[]
template __declspec(noinline) CCCreature *&ECBase::ECDynArray<CCCreature *>::operator[](unsigned int);

// FUNCTION: 0x0062F680 ECBase::ECDynArray<CCItem* >::At
template void *ECBase::ECDynArray<CCItem *>::At(unsigned int);
