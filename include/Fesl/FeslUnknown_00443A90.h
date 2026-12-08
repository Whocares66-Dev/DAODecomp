#pragma once

#include "Fesl/FeslUnknown_00442940.h"
#include "Fesl/FeslUnknown_00443450.h"

namespace Fesl
{

// Node allocated by the FESL free-list pool. The constructor installs
// 0x00AE59B0.
typedef ValuePoolNode<UserRecordEntry> RecordPoolNode;

} // namespace Fesl
