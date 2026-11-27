#include "OC3Ent/Face/FxAnimSet.h"
#include "OC3Ent/Face/FxArchive.h"

namespace OC3Ent {
namespace Face {

// FUNCTION: 0x00A0B560
FxAnimSet::FxAnimSet()
{
}

// FUNCTION: 0x00A0B5D0
FxAnimSet::~FxAnimSet()
{
}

// FUNCTION: 0x00A0B640
void FxAnimSet::Serialize(FxArchive& arc)
{
    FxNamedObject::Serialize(arc);
    arc.FUN_00A0F520("FxAnimSet", 0, 0);
    arc << owningActorName << animGroup;
}

// The compiler's scalar deleting destructor, emitted with the vftable in this file.
// FUNCTION: 0x00A0B780 OC3Ent::Face::FxAnimSet::`scalar deleting destructor'

}
}
