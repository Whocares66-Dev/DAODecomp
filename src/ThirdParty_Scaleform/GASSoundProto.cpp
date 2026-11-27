// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxSoundObject.h"

template<> GASPrototype<GASSoundObject>::GASPrototype(GASStringContext*, GASObject*, const GASFunctionRef&);
template<> void GASPrototype<GASSoundObject>::InitFunctionMembers(GASStringContext*, const GASNameFunction*, GASObject*);
extern const GASNameFunction DAT_00B51E20[];

// FUNCTION: 0x009B9CA0
GASSoundProto::GASSoundProto(GASStringContext* sc, GASObject* prototype, const GASFunctionRef& constructor)
    : GASPrototype<GASSoundObject>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, DAT_00B51E20, prototype);
}
