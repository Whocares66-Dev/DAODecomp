// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASStyleSheetProto.h"
#include "gfx/GFxAsBroadcaster.h"

// Returns Object_StyleSheet (0x1F) for GASStyleSheetObject (GASObjectInterface
// slot 2).
// FUNCTION: 0x009AE0D0
GASObjectInterface::ObjectType GASStyleSheetObject::GetObjectType() const
{
    return Object_StyleSheet;
}

// FUNCTION: 0x009AE0F0 GASStyleSheetObject::~GASStyleSheetObject

// FUNCTION: 0x009AE150
GASStyleSheetObject::GASStyleSheetObject(GASEnvironment *penv)
{
    GASStringContext *psc = penv->GetSC();
    Set__proto__(psc, penv->GetPrototype(GASBuiltin_StyleSheet));
    GASAsBroadcaster::Initialize(psc, this);
    GASAsBroadcaster::AddListener(penv, this, this);
}

// FUNCTION: 0x009AE260 GASPrototype<GASStyleSheetObject,GASEnvironment>::GASPrototype
template GASPrototype<GASStyleSheetObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                         const GASFunctionRef &);
