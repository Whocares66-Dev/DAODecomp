#pragma once

#include "Fesl/FeslUnknown_004425C0.h"

namespace Fesl
{

template <class T> class ValuePoolNode;
struct UserRecordEntry;

// The first list embedded at +0x04 in 0x004430B0 ends at the next member,
// +0x30. It installs 0x00AE59E0 after base construction, and its deleting
// destructor folds with 0x00442A50.
typedef PoolList<ValuePoolNode<UserRecordEntry> > UserRecordList;

typedef char FeslUnknown_00442A80_size[sizeof(UserRecordList) == 0x2c ? 1 : -1];

} // namespace Fesl
