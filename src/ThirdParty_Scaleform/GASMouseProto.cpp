// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMouse.h"

template <>
GASPrototype<GASMouse>::GASPrototype(GASStringContext *, GASObject *,
                                     const GASFunctionRef &);
template <>
void GASPrototype<GASMouse>::InitFunctionMembers(GASStringContext *,
                                                 const GASNameFunction *,
                                                 GASObject *);
extern const GASNameFunction DAT_00B52F74[];

// FUNCTION: 0x009C0A50
GASMouseProto::GASMouseProto(GASStringContext *sc, GASObject *prototype,
                             const GASFunctionRef &constructor)
    : GASPrototype<GASMouse>(sc, prototype, constructor) {
  InitFunctionMembers(sc, DAT_00B52F74, prototype);
}
