// ECDynArray<ECBase::ECString>::Clear(bool) (the library's ECDynArray<std::wstring>), the header's template body
// instantiated here. The emptied vector's destructor is a call in the exe (std::vector<std::wstring>::~vector 0x00406A60).
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

template<> std::vector<ECBase::ECString>::~vector();

// FUNCTION: 0x004A68B0 ECBase::ECDynArray<ECBase::ECString>::Clear
template void ECBase::ECDynArray<ECBase::ECString>::Clear(bool);
