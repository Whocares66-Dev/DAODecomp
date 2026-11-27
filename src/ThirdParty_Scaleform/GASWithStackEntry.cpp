// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxCharacter.h"

// FUNCTION: 0x009333B0
GASObjectInterface *GASWithStackEntry::GetObjectInterface() const {
  return IsObject ? (GASObjectInterface *)static_cast<GASObject *>(
                        pObjectOrChar.GetPtr())
                  : (GASObjectInterface *)static_cast<GFxASCharacter *>(
                        pObjectOrChar.GetPtr());
}
