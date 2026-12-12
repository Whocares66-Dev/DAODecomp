#pragma once

#include "Fesl/FeslUnknown_004425C0.h"
#include "Fesl/FeslUnknown_00443A90.h"

namespace Fesl
{

// The first list embedded at +0x04 in 0x004430B0 ends at the next member,
// +0x30. It installs 0x00AE59E0 after base construction, and its deleting
// destructor folds with 0x00442A50.
typedef PoolList<RecordPoolNode> UserRecordList;

} // namespace Fesl
