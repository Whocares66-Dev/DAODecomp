// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxStream.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxLog.h"

// GFxLogBase<T>: the SDK's log mixin (GFxLogBase.h), 0x0090C4A0..0x0091DE10 cluster.
class GFxLoadProcess;
class GFxLoaderImpl;
class GFxLog;
class GFxSharedStateImpl;
class GFxStream;

template GFxLogBase<GFxLoaderImpl>::~GFxLogBase();
template GFxLogBase<GFxLoadProcess>::~GFxLogBase();
template GFxLogBase<GFxSharedStateImpl>::~GFxLogBase();
template GFxLogBase<GFxStream>::~GFxLogBase();

// FUNCTION: 0x0090C4A0 GFxLogBase<GFxLog>::LogError
template void GFxLogBase<GFxLog>::LogError(const char *pfmt, ...) const;

// FUNCTION: 0x0090C4E0 GFxLogBase<GFxLog>::LogMessage
template void GFxLogBase<GFxLog>::LogMessage(const char *pfmt, ...) const;

// FUNCTION: 0x00910540 GFxLogBase<GFxStream>::LogParse
template void GFxLogBase<GFxStream>::LogParse(const char *, ...) const;

// FUNCTION: 0x00910580 GFxLogBase<GFxLoadProcess>::LogError
template void GFxLogBase<GFxLoadProcess>::LogError(const char *, ...) const;

// FUNCTION: 0x009105E0 GFxLogBase<GFxLoadProcess>::LogParse
template void GFxLogBase<GFxLoadProcess>::LogParse(const char *, ...) const;

// FUNCTION: 0x009134C0 GFxLogBase<GFxSharedStateImpl>::`scalar deleting destructor'
// FUNCTION: 0x009134E0 GFxLogBase<GFxLoaderImpl>::`scalar deleting destructor'
// FUNCTION: 0x00913CB0 GFxLogBase<GFxLog>::LogScriptWarning
template void GFxLogBase<GFxLog>::LogScriptWarning(const char *, ...) const;

// FUNCTION: 0x00915B40 GFxLogBase<GFxStream>::`scalar deleting destructor'
// FUNCTION: 0x00917490 GFxLogBase<GFxLog>::LogWarning
template void GFxLogBase<GFxLog>::LogWarning(const char *, ...) const;

// FUNCTION: 0x00918060 GFxLogBase<GFxStream>::LogWarning
template void GFxLogBase<GFxStream>::LogWarning(const char *, ...) const;

// FUNCTION: 0x0091DE10 GFxLogBase<GFxLoadProcess>::`scalar deleting destructor'
