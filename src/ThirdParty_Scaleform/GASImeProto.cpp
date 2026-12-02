// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASImeProto.h"

template <> GASPrototype<GASIme, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);
template <>
void GASPrototype<GASIme, GASEnvironment>::InitFunctionMembers(GASStringContext *, const GASNameFunction *,
                                                               GASObject *);
extern const GASNameFunction DAT_00B54960[];

// FUNCTION: 0x009CB120
GASImeProto::GASImeProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASIme, GASEnvironment>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, DAT_00B54960, prototype);
}

// FUNCTION: 0x009CB070 GASPrototype<GASIme,GASEnvironment>::~GASPrototype
template GASPrototype<GASIme, GASEnvironment>::~GASPrototype();
