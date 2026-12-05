// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxCharacter.h"

template GFxLogBase<GASEnvironment>::~GFxLogBase();

// FUNCTION: 0x00965C70 GFxLogBase<GASEnvironment>::`scalar deleting destructor'

// FUNCTION: 0x00966E50 GFxLogBase<GFxCharacter>::LogError
template void GFxLogBase<GFxCharacter>::LogError(const char *, ...) const;

// FUNCTION: 0x00966E90 GFxLogBase<GFxCharacter>::LogWarning
template void GFxLogBase<GFxCharacter>::LogWarning(const char *, ...) const;

// FUNCTION: 0x00966ED0 GFxLogBase<GFxCharacter>::LogScriptError
template void GFxLogBase<GFxCharacter>::LogScriptError(const char *, ...) const;
