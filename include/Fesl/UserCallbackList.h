#pragma once

#include "Fesl/PoolNodeList.h"
#include "Fesl/UserCallback.h"

namespace Fesl
{

// The second list in 0x004430B0 substitutes the 0x24-byte node variant.
typedef PoolList<CallbackPoolNode> UserCallbackList;

} // namespace Fesl
