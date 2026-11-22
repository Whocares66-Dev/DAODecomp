// VC8 unchecked list iterator keeps both container and node pointers.
// The original is the _Find loop, with ECString elements (comparison at 0x004C0DE0).
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#define _HAS_ITERATOR_DEBUGGING 0
#include <list>
#include <algorithm>

namespace ECBase {

}

// FUNCTION: 0x004E6620 std::_Find
template std::list<ECBase::ECString>::_Iterator<false> std::_Find(std::list<ECBase::ECString>::_Iterator<false>, std::list<ECBase::ECString>::_Iterator<false>, const ECBase::ECString&);


