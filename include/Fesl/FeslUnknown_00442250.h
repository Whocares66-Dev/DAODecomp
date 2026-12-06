#pragma once

#include <stddef.h>
#include <EASTL/set.h>
#include "Fesl/FeslUnknown_004424B0.h"

namespace Fesl
{

typedef eastl::set<UserKey> UserKeySet;

typedef char FeslUnknown_00442250_node_value_offset[offsetof(UserKeySet::node_type, mValue) == 0x10 ? 1 : -1];
typedef char FeslUnknown_00442250_node_size[sizeof(UserKeySet::node_type) == 0x28 ? 1 : -1];
typedef char FeslUnknown_00442250_size[sizeof(UserKeySet) == 0x1C ? 1 : -1];

} // namespace Fesl
