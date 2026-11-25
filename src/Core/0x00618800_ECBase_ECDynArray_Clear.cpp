#include "ECBase/ECDynArray.h"
#include <utility>

// the pad element's constructor is out of line (0x00616F90, folded with other id/float resets)
template<> std::pair<unsigned int, float>::pair();

// LodManager::RebuildBands 0x00618DC0
// FUNCTION: 0x00618800 ECBase::ECDynArray<std::pair<unsigned int, float> >::Clear
template void ECBase::ECDynArray<std::pair<unsigned int, float> >::Clear(bool release);
