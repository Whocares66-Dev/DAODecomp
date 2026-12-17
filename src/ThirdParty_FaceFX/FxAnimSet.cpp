#include "OC3Ent/Face/FxClass.h"
#include <new>
#include "OC3Ent/Face/FxAnimSet.h"
#include "OC3Ent/Face/FxArchive.h"

namespace OC3Ent
{
namespace Face
{

FxClass *g_fxAnimSetClass;
extern FxClass *g_fxNamedObjectClass;

// FUNCTION: 0x00A0B560
FxAnimSet::FxAnimSet()
{
}

// FUNCTION: 0x00A0B5D0
FxAnimSet::~FxAnimSet()
{
}

// FUNCTION: 0x00A0B640
void FxAnimSet::Serialize(FxArchive &arc)
{
    FxNamedObject::Serialize(arc);
    arc.SerializeClassVersion("FxAnimSet", 0, 0);
    arc << owningActorName << animGroup;
}

// FUNCTION: 0x00A0B780 OC3Ent::Face::FxAnimSet::`scalar deleting destructor'

// FUNCTION: 0x00A0B7A0
FxClass *FxAnimSet::vf00()
{
    FxClass *type = g_fxAnimSetClass;
    if (!type)
        g_fxAnimSetClass = type = FxAnimSet::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A0B7C0
void FxAnimSet::vf04()
{
    FxClass *type = g_fxAnimSetClass;
    if (!type)
        g_fxAnimSetClass = type = FxAnimSet::ConstructClassDesc();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A0B680
FxObject *FxAnimSet::CreateObject()
{
    return new FxAnimSet;
}

// FUNCTION: 0x00A0B6F0
FxClass *FxAnimSet::ConstructClassDesc()
{
    return new FxClass("FxAnimSet", 0,
                       g_fxNamedObjectClass ? g_fxNamedObjectClass
                                            : (g_fxNamedObjectClass = FxNamedObject::ConstructClassDesc()),
                       sizeof(FxAnimSet), FxAnimSet::CreateObject);
}

// Folded with Stub::GetAddress_0xC at 0x00403C70.
const FxAnimGroup &FxAnimSet::GetAnimGroup() const
{
    return animGroup;
}

} // namespace Face
} // namespace OC3Ent
