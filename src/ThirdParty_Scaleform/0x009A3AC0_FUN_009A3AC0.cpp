// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxTextFormat.h"

// The TextFormat prototype's member lookup: constructor and __constructor__ fall back to the prototype's
// constructor functions.
// FUNCTION: 0x009A3AC0 GASPrototype<GASTextFormatObject,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASTextFormatObject, GASEnvironment>::GetMemberRaw(GASStringContext*, const GASString&, GASValue*);