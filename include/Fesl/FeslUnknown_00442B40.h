#pragma once

#include "Fesl/FeslUnknown_004425C0.h"

namespace Fesl
{

template <class T> class ValuePoolNode;
struct UserCallbackEntry;

// The second list in 0x004430B0 substitutes the 0x24-byte node variant.
typedef PoolList<ValuePoolNode<UserCallbackEntry> > UserCallbackList;

typedef char FeslUnknown_00442B40_size[sizeof(UserCallbackList) == 0x2c ? 1 : -1];

} // namespace Fesl
