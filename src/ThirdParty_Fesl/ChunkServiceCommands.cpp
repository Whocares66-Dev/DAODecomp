// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00420960.h"
#include "Fesl/LegacyCommand.h"

namespace Fesl
{
extern const char *g_chunkDomain;

// FUNCTION: 0x00ACE420 Fesl::`dynamic initializer for 'g_chunkCmdGetNextChunk''
HandlerKey g_chunkCmdGetNextChunk = {g_chunkDomain, "GetNextChunk", 0};

// FUNCTION: 0x00ACE430 Fesl::`dynamic initializer for 'g_chunkCmdExpireAllChunks''
LegacyCommand g_chunkCmdExpireAllChunks = {g_chunkDomain, "ExpireAllChunks", 0};
} // namespace Fesl
