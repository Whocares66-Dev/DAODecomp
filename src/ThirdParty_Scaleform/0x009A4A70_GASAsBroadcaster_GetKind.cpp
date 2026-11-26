#include "gfx/GFxAsBroadcaster.h"

// Emits GASAsBroadcaster::GetObjectType (returns Object_AsBroadcaster = 0x23, GASObjectInterface slot 2).
GASPrototype<GASAsBroadcaster>* Emit_GASAsBroadcaster(GASStringContext* psc, GASObject* pprototype)
{
    return new GASPrototype<GASAsBroadcaster>(psc, pprototype);
}

// FUNCTION: 0x009A4A70 GASAsBroadcaster::GetObjectType
