// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxButton.h"

// Emits GASButtonObject::GetObjectType (returns Object_ButtonASObject = 0xC,
// GASObjectInterface slot 2).
GASPrototype<GASButtonObject> *Emit_GASButtonObject(GASStringContext *psc,
                                                    GASObject *pprototype) {
  return new GASPrototype<GASButtonObject>(psc, pprototype);
}

// FUNCTION: 0x0096FF80 GASButtonObject::GetObjectType
