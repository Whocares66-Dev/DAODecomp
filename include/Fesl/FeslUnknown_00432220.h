#pragma once
#include "Fesl/FeslUnknown_00431300.h"
#include <stddef.h>
#include <string.h>

namespace Fesl
{
// The session settings (session +0x10). The copy operation at 0x00432220 copies both texts, both flags and the
// 16-byte locale. Initialize allocates 0x45C bytes and sets the first flag after construction.
class FeslUnknown_00432220
{
  public:
    FeslUnknown_00432220(const char *locale, int mode, int flags, const FeslUnknown_00431300 *names); // 0x004322F0
    // 0x004322F0 with mode 2, no flags and no names, inlined by the session constructor 0x00435070.
    explicit __forceinline FeslUnknown_00432220(const char *localeCode) : mode(2), flags(0)
    {
        names.text[0] = 0;
        names.shortText[0] = 0;
        // HACK(0x00435070): volatile stores keep the locale address computed after the two flags.
        *(volatile bool *)&enabled = false; // HACK(0x00435070)
        *(volatile bool *)&unk449 = false;  // HACK(0x00435070)
        locale[0] = 0;
        if (!localeCode)
            locale[0] = 0;
        else
            strncpy(locale, localeCode, 16);
    }
    FeslUnknown_00432220 &operator=(const FeslUnknown_00432220 &other); // 0x00432220
    int mode;
    int flags;
    FeslUnknown_00431300 names; // +0x08, copied by 0x00431300
    bool enabled;
    bool unk449;
    char locale[16];
};
typedef char FeslUnknown_00432220_enabled[offsetof(FeslUnknown_00432220, enabled) == 0x448 ? 1 : -1];
typedef char FeslUnknown_00432220_size[sizeof(FeslUnknown_00432220) == 0x45C ? 1 : -1];
} // namespace Fesl
