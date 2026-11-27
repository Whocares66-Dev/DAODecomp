// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxNumber.h"

template <>
GASPrototype<GASNumberObject>::GASPrototype(GASStringContext *, GASObject *,
                                            const GASFunctionRef &);
template <>
void GASPrototype<GASNumberObject>::InitFunctionMembers(GASStringContext *,
                                                        const GASNameFunction *,
                                                        GASObject *);

extern const GASNameFunction DAT_00B50E84[];

// FUNCTION: 0x009B3840
GASNumberProto::GASNumberProto(GASStringContext *psc, GASObject *prototype,
                               const GASFunctionRef &constructor)
    : GASPrototype<GASNumberObject>(psc, prototype, constructor) {
  InitFunctionMembers(psc, DAT_00B50E84, prototype);
}
