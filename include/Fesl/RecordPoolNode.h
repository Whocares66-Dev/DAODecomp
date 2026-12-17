#pragma once

#include "Fesl/UserCallback.h"
#include "Fesl/UserRecordEntry.h"

namespace Fesl
{

// Node allocated by the FESL free-list pool. The constructor installs
// 0x00AE59B0.
typedef ValuePoolNode<UserRecordEntry> RecordPoolNode;

} // namespace Fesl
