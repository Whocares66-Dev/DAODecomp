#pragma once

#include "Fesl/FeslUnknown_004425C0.h"

namespace Fesl
{

// The second list in 0x004430B0 substitutes the 0x24-byte node variant.
class UserCallbackList : public PoolNodeList
{
  public:
    // The implicit destructor supplies the scalar deleting destructor at
    // 0x00442BF0.
    PoolNode *CreateNodes(unsigned count);     // 0x00442B40
    void *SetAt(int index, const void *value); // 0x00442CE0
};

typedef char FeslUnknown_00442B40_size[sizeof(UserCallbackList) == 0x2c ? 1 : -1];

} // namespace Fesl
