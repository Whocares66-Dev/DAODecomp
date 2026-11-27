// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStage.h"

template <>
GASPrototype<GASStageObject>::GASPrototype(GASStringContext *, GASObject *,
                                           const GASFunctionRef &);
template <>
void GASPrototype<GASStageObject>::InitFunctionMembers(GASStringContext *,
                                                       const GASNameFunction *,
                                                       GASObject *);
extern const GASNameFunction DAT_00B52914[];

// FUNCTION: 0x009BE070
GASStageProto::GASStageProto(GASStringContext *sc, GASObject *prototype,
                             const GASFunctionRef &constructor)
    : GASPrototype<GASStageObject>(sc, prototype, constructor) {
  InitFunctionMembers(sc, DAT_00B52914, prototype);
}
