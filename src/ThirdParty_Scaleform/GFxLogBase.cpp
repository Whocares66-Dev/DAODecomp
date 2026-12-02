// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFunction.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxAction.h"

// GFxLogBase<T>: the SDK's log mixin (GFxLogBase.h). Each class that derives
// from it gets its own vftable and compiler-made scalar deleting destructor;
// they are emitted here by explicit instantiation. The deleting destructors of
// the shared-state, stream and environment instantiations are the same function
// body.
#include "gfx/GFxLog.h"
#include "gfx/GFxCharacter.h"

class GASFnCall;
class GFxLoadProcess;
class GFxLoaderImpl;
class GFxLog;
class GFxActionLogger;
class GFxCharacter;
class GASEnvironment;
class GFxSharedStateImpl;
class GFxStream;

template GFxLogBase<GFxLog>::~GFxLogBase();
template GFxLogBase<GFxLoaderImpl>::~GFxLogBase();
template GFxLogBase<GFxLoadProcess>::~GFxLogBase();
template GFxLogBase<GASFnCall>::~GFxLogBase();
template GFxLogBase<GFxActionLogger>::~GFxLogBase();
template GFxLogBase<GFxCharacter>::~GFxLogBase();
template GFxLogBase<GASEnvironment>::~GFxLogBase();
template GFxLogBase<GFxSharedStateImpl>::~GFxLogBase();
template GFxLogBase<GFxStream>::~GFxLogBase();

// FUNCTION: 0x00511010 GFxLogBase<GFxLog>::`scalar deleting destructor'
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
// FUNCTION: 0x00931790 GFxLogBase<GASFnCall>::`scalar deleting destructor'
// FUNCTION: 0x00933BE0 GFxLogBase<GASFnCall>::LogScriptMessage
template void GFxLogBase<GASFnCall>::LogScriptMessage(const char *, ...) const;

// FUNCTION: 0x00933C40 GFxLogBase<GASEnvironment>::LogError
template void GFxLogBase<GASEnvironment>::LogError(const char *, ...) const;

// FUNCTION: 0x00933C70 GFxLogBase<GASEnvironment>::LogAction
template void GFxLogBase<GASEnvironment>::LogAction(const char *, ...) const;

// FUNCTION: 0x00933CB0 GFxLogBase<GFxStream>::LogParseAction
template void GFxLogBase<GFxStream>::LogParseAction(const char *, ...) const;

// FUNCTION: 0x00933CF0 GFxLogBase<GFxLoadProcess>::LogParseAction
template void GFxLogBase<GFxLoadProcess>::LogParseAction(const char *, ...) const;

// FUNCTION: 0x00934020 GFxLogBase<GFxActionLogger>::`scalar deleting destructor'
// FUNCTION: 0x009470E0 GFxLogBase<GFxStream>::LogParseShape
template void GFxLogBase<GFxStream>::LogParseShape(const char *, ...) const;

// FUNCTION: 0x0094F110 GFxLogBase<GFxLog>::LogScriptError
template void GFxLogBase<GFxLog>::LogScriptError(const char *, ...) const;

// FUNCTION: 0x00965C70 GFxLogBase<GASEnvironment>::`scalar deleting destructor'

// FUNCTION: 0x00966E50 GFxLogBase<GFxCharacter>::LogError
template void GFxLogBase<GFxCharacter>::LogError(const char *, ...) const;

// FUNCTION: 0x00966E90 GFxLogBase<GFxCharacter>::LogWarning
template void GFxLogBase<GFxCharacter>::LogWarning(const char *, ...) const;

// FUNCTION: 0x00966ED0 GFxLogBase<GFxCharacter>::LogScriptError
template void GFxLogBase<GFxCharacter>::LogScriptError(const char *, ...) const;

// FUNCTION: 0x0097B760 GFxLogBase<GFxCharacter>::`scalar deleting destructor'
