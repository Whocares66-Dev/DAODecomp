#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "CCModule.h"
#include "CSAreaList.h"

// FUNCTION: 0x005FE590 ECBase::ECDynArray<CSAreaList::Entry>::At
template void *ECBase::ECDynArray<CSAreaList::Entry>::At(unsigned int);

// FUNCTION: 0x005FE5E0 ECBase::ECDynArray<TagIndexEntry >::At
template void *ECBase::ECDynArray<TagIndexEntry>::At(unsigned int);
