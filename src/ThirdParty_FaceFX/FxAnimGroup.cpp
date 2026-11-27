#include "OC3Ent/Face/FxAnimGroup.h"
#include "OC3Ent/Face/FxArchive.h"

namespace OC3Ent {
namespace Face {

// FUNCTION: 0x00A0CC20
FxAnimGroup::~FxAnimGroup()
{
}

// FUNCTION: 0x00A0CC80
FxAnimGroup::FxAnimGroup()
    : anims(0)
{
}

// The compiler's scalar deleting destructor, emitted with the vftable in this file.
// FUNCTION: 0x00A0CCD0 OC3Ent::Face::FxAnimGroup::`scalar deleting destructor'

// FUNCTION: 0x00A0D910
FxAnimGroup::FxAnimGroup(const FxAnimGroup& other)
    : FxNamedObject(other), anims(other.anims)
{
}

// FUNCTION: 0x00A0DB50
void FxAnimGroup::Serialize(FxArchive& arc)
{
    FxNamedObject::Serialize(arc);
    arc.FUN_00A0F520("FxAnimGroup", 0, 0);
    anims.Serialize(arc);
}

}
}
