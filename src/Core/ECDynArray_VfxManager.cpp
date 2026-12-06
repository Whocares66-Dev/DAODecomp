#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "VfxManager.h"

typedef VfxManager::KeptEffect VisualEffectEntry;

// FUNCTION: 0x0079D530 ECBase::ECDynArray<VfxManager::KeptEffect>::At
template void *ECBase::ECDynArray<VisualEffectEntry>::At(unsigned int);

// FUNCTION: 0x0079DE70 ECBase::ECDynArray<VfxManager::KeptEffect>::Reserve
template void ECBase::ECDynArray<VisualEffectEntry>::Reserve(unsigned int);

// FUNCTION: 0x0079DEA0 ECBase::ECDynArray<VfxManager::KeptEffect>::ECDynArray
template ECBase::ECDynArray<VisualEffectEntry>::ECDynArray(unsigned int);

// FUNCTION: 0x0079E110 ECBase::ECDynArray<VfxManager::KeptEffect>::Clear
template void ECBase::ECDynArray<VisualEffectEntry>::Clear(bool);
