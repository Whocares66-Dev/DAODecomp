#pragma once
#include <stddef.h>

namespace Fesl
{

// The session the dispatcher keeps at +0x7C (FeslUnknown_00431AA0::session): 0x930 bytes, built by 0x00435070.
class FeslUnknown_00435070
{
  public:
    void FUN_00433A90(); // 0x00433A90, called when the dispatcher reports an error (0x00433B10)

    char unk000[0x930];
};

typedef char FeslUnknown_00435070_size[sizeof(FeslUnknown_00435070) == 0x930 ? 1 : -1];

} // namespace Fesl
