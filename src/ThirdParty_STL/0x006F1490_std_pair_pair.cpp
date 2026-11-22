#include <utility>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T> struct ECDynArray { int pad[7]; ECDynArray(); ECDynArray(const ECDynArray&); };
}
// FUNCTION: 0x006F1490 std::pair<ECBase::ECString,ECBase::ECDynArray<ECBase::ECString>>::pair
template class std::pair<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString>>;
