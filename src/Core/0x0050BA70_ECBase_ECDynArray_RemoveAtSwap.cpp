// ECDynArray<void*>::RemoveAtSwap: moves the last element into index and drops the last, when the start is set and the
// index is in range (the template is defined in ECBase/ECDynArray.h).
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x0050BA70 ECBase::ECDynArray<void*>::RemoveAtSwap
template void ECBase::ECDynArray<void*>::RemoveAtSwap(unsigned int);
