#include "../../include/GFxLog.h"

// GFxLogBase<GFxLog>::LogError: forwards the formatted message to the log's LogMessageVarg (second slot). The
// SDK's template member (GFXLOG_MESSAGE_FUNC); the game has one out-of-line copy, which every caller shares.
// FUNCTION: 0x0090C4A0 GFxLogBase<GFxLog>::LogError
template void GFxLogBase<GFxLog>::LogError(const char* pfmt, ...) const;
