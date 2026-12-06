#pragma once

#include <EASTL/set.h>

namespace Fesl
{

class UserInfo;

typedef eastl::set<UserInfo *> TempIdSet;

typedef char FeslUnknown_004422B0_node_size[sizeof(TempIdSet::node_type) == 0x14 ? 1 : -1];
typedef char FeslUnknown_004422B0_size[sizeof(TempIdSet) == 0x1C ? 1 : -1];

} // namespace Fesl
