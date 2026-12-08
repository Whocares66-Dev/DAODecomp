#pragma once

#include "Fesl/FeslUnknown_004425C0.h"

namespace Fesl
{

template <class T> class ValuePoolNode;
struct UserCallbackEntry;

// The second list in 0x004430B0 substitutes the 0x24-byte node variant.
typedef PoolList<ValuePoolNode<UserCallbackEntry> > UserCallbackList;

} // namespace Fesl
