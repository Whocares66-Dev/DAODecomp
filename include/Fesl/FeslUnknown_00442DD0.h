#pragma once

#include <EASTL/fixed_vector.h>

namespace Fesl
{

// 8-slot inline pointer vector initialized by 0x00442DD0. Both embeddings in
// 0x00433970 leave 0x34 bytes for this member, before the two trailing dwords.
typedef eastl::fixed_vector<void *, 8> InlinePtrVector;

typedef char FeslUnknown_00442DD0_size[sizeof(InlinePtrVector) == 0x34 ? 1 : -1];

} // namespace Fesl
