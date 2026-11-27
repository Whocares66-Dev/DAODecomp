// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"

struct GASLazyClassEntry {
  void *pFactory;
  GPtr<GASObject> pObject;
};

// Looks up a lazy class entry in GASGlobalContext (+0x278) by GASString (passed
// by value).
// FUNCTION: 0x00939010
GASLazyClassEntry *__fastcall FUN_00939010(GASGlobalContext *self, void *,
                                           GASString name) {
  GASStringHash<GASLazyClassEntry> *table =
      reinterpret_cast<GASStringHash<GASLazyClassEntry> *>((char *)self +
                                                           0x278);
  GASLazyClassEntry *entry = table->get_CaseCheck(name, true);
  if (entry)
    return entry;
  return 0;
}
