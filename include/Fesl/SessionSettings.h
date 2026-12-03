#pragma once
#include "Fesl/SessionNames.h"
#include <stddef.h>
#include <string.h>

namespace Fesl
{
// The session settings (session +0x10). The copy operation at 0x00432220 copies both texts, both flags and the
// 16-byte locale. Initialize allocates 0x45C bytes and sets the first flag after construction.
class SessionSettings
{
  public:
    SessionSettings(const char *locale, int mode, int flags, const SessionNames *names); // 0x004322F0
    // 0x004322F0 with mode 2, no flags and no names, inlined by the session constructor 0x00435070.
    explicit __forceinline SessionSettings(const char *localeCode) : mode(2), flags(0)
    {
        names.text[0] = 0;
        names.shortText[0] = 0;
        // HACK(0x00435070): volatile stores keep the locale address computed after the two flags.
        *(volatile bool *)&enabled = false; // HACK(0x00435070)
        *(volatile bool *)&flag449 = false; // HACK(0x00435070)
        locale[0] = 0;
        if (!localeCode)
            locale[0] = 0;
        else
            strncpy(locale, localeCode, 16);
    }
    SessionSettings &operator=(const SessionSettings &other); // 0x00432220
    int mode;
    int flags;
    SessionNames names; // +0x08, copied by 0x00431300
    bool enabled;
    bool flag449;
    char locale[16];
};
typedef char SessionSettings_enabled[offsetof(SessionSettings, enabled) == 0x448 ? 1 : -1];
typedef char SessionSettings_size[sizeof(SessionSettings) == 0x45C ? 1 : -1];
} // namespace Fesl
