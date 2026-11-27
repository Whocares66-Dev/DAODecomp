// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxSelection.h"

template <>
GASPrototype<GASSelection>::GASPrototype(GASStringContext *, GASObject *,
                                         const GASFunctionRef &);
template <>
void GASPrototype<GASSelection>::InitFunctionMembers(GASStringContext *,
                                                     const GASNameFunction *,
                                                     GASObject *);
extern const GASNameFunction DAT_00B52C20[];

// FUNCTION: 0x009BF310
GASSelectionProto::GASSelectionProto(GASStringContext *sc, GASObject *prototype,
                                     const GASFunctionRef &constructor)
    : GASPrototype<GASSelection>(sc, prototype, constructor) {
  InitFunctionMembers(sc, DAT_00B52C20, prototype);
}
