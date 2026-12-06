// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00420960.h"
#include "Fesl/LegacyCommand.h"

namespace Fesl
{
const char *g_fplaDomain = "fpla";

// FUNCTION: 0x00ACE440 Fesl::`dynamic initializer for 'g_fplaCmdEnterLocation''
HandlerKey g_fplaCmdEnterLocation = {g_fplaDomain, "EnterLocation", 0};

// FUNCTION: 0x00ACE450 Fesl::`dynamic initializer for 'g_fplaCmdLeaveLocation''
LegacyCommand g_fplaCmdLeaveLocation = {g_fplaDomain, "LeaveLocation", 0};

// FUNCTION: 0x00ACE460 Fesl::`dynamic initializer for 'g_fplaCmdKickFromLocation''
LegacyCommand g_fplaCmdKickFromLocation = {g_fplaDomain, "KickFromLocation", 0};
} // namespace Fesl
