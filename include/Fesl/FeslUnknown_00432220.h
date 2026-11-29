#pragma once
#include <stddef.h>

namespace Fesl
{
// The copy operation at 0x00432220 copies both buffers, both flags and the 16-byte string.
// Initialize allocates 0x45C bytes and sets the first flag after construction.
class FeslUnknown_00432220
{
  public:
    FeslUnknown_00432220(const char *locale, int mode, int flags, const char *name); // 0x004322F0
    int mode;
    int flags;
    char name[0x400];
    char shortName[0x40];
    bool enabled;
    bool unk449;
    char locale[16];
};
typedef char FeslUnknown_00432220_enabled[offsetof(FeslUnknown_00432220, enabled) == 0x448 ? 1 : -1];
typedef char FeslUnknown_00432220_size[sizeof(FeslUnknown_00432220) == 0x45C ? 1 : -1];
} // namespace Fesl
