// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxExternalInterface.h"

template <>
void GASPrototype<GASExternalInterface>::InitFunctionMembers(GASStringContext *, const GASNameFunction *, GASObject *);
extern const GASNameFunction DAT_00B54C48[];

// FUNCTION: 0x009CB910 GASPrototype<GASExternalInterface>::GetMemberRaw

// FUNCTION: 0x009CB810 GASPrototype<GASExternalInterface,GASEnvironment>::GASPrototype
// FUNCTION: 0x009CBBB0
GASExternalInterfaceProto::GASExternalInterfaceProto(GASStringContext *sc, GASObject *prototype,
                                                     const GASFunctionRef &constructor)
    : GASPrototype<GASExternalInterface>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, DAT_00B54C48, prototype);
}

// FUNCTION: 0x009CBAD0 GASPrototype<GASExternalInterface,GASEnvironment>::~GASPrototype
template GASPrototype<GASExternalInterface, GASEnvironment>::~GASPrototype();

template GASPrototype<GASExternalInterface, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                          const GASFunctionRef &);
