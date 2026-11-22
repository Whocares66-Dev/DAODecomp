#include <vector>
#include <algorithm>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {  }
typedef std::vector<ECBase::ECString>::iterator Iter;
// FUNCTION: 0x004ABE60 std::_Equal
template bool __cdecl std::_Equal(ECBase::ECString*, ECBase::ECString*, Iter, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);
