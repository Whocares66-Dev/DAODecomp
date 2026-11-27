#include "gfx/GRefCount.h"
#include "GFxSystemFontResourceKey.h"

struct Obj {
  void *FUN_0090FCC0(void *);
};

struct Object {
  char *p;
  Obj *FUN_0090F2A0(const char *);
};

int **__fastcall FUN_0090F280(int **);

// From src/ThirdParty_Scaleform/0x0095EA30_FUN_0095EA30.cpp
// FUNCTION: 0x0095EA30
GFxSystemFontResourceKey::GFxSystemFontResourceKey(char *name, unsigned flags,
                                                   Ref *resource) throw() {
  *(Ref *volatile *)&unk10 = 0;
  FUN_0090F280(&unk14.p);
  SetRefCountMode(1);
  Object temp;
  unk14.Assign(*(RCPtr *)temp.FUN_0090F2A0(name)->FUN_0090FCC0(&name));
  char *p = name;
  if ((InterlockedExchangeAdd((LONG *)(p + 8), -1) - 1) == 0)
    GMemory::Free(p);
  p = temp.p;
  if ((InterlockedExchangeAdd((LONG *)(p + 8), -1) - 1) == 0)
    GMemory::Free(p);
  unk18 = flags & 3;
  if (resource)
    resource->vt->add(resource);
  if (unk10)
    unk10->vt->release(unk10, 0);
  unk10 = resource;
}
