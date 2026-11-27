#include <stddef.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "GASKeyAsObject/KeyListener.h" // verified class header (tools/adopt.py)

class RefThing {
public:
  int pad[3];
  int *FUN_00419080();
};
struct RefVTable {
  void(__fastcall *unused)(void *, int);
  void(__fastcall *release)(void *, int);
};
struct RefObject {
  int pad[2];
  RefVTable *vtable;
};
// Initializes key state and creates its listener.
// FUNCTION: 0x00939F00
GASKeyAsObject::GASKeyAsObject(RefThing *p) throw() : GASObject(0) {
  unk30 = 0;
  unk34 = 0;
  unk38 = 0;
  unk3C = 0;
  unk40 = 0;
  unk44 = 0;
  unk48 = 0;
  unk4C = 0;
  unk50 = 0;
  unk54 = 0;
  unk58 = p;
  if (p) {
    int *q = p->FUN_00419080();
    int *old = unk54;
    if (old && --*old == 0)
      GMemory::Free(old);
    unk54 = q;
  } else
    unk54 = 0;
  unk5C = 0;
  KeyListener *listener = new KeyListener(this);
  if (unk5C)
    ((RefObject *)unk5C)->vtable->release(unk5C, 0);
  unk5C = listener;
}
