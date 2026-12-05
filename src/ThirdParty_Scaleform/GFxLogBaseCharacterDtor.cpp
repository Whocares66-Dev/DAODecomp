// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLog.h"
#include "gfx/GFxCharacter.h"

template GFxLogBase<GFxCharacter>::~GFxLogBase();

// FUNCTION: 0x0097B760 GFxLogBase<GFxCharacter>::`scalar deleting destructor'
