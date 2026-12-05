#include "PCH/FaceFXPCH.h"
#include <new>
#include "OC3Ent/Face/FxObject.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxDataContainer.h"
#include "OC3Ent/Face/FxAnimCurve.h"
#include "OC3Ent/Face/FxFaceGraphNodeLink.h"

namespace OC3Ent
{
namespace Face
{

FxClass *g_fxObjectClass;

// FUNCTION: 0x00A12A00
inline FxObject::FxObject()
{
}

// FUNCTION: 0x00A12A10
inline FxObject::~FxObject()
{
}

// FUNCTION: 0x00A12A20
void FxObject::Serialize(FxArchive &arc)
{
    arc.SerializeClassVersion("FxObject", 0, 0);
}

// FUNCTION: 0x00A12A50
FxObject *FUN_00A12A50()
{
    return new FxObject;
}

// FUNCTION: 0x00A12A70
FxClass *FxObject::ConstructClassDesc()
{
    return new FxClass("FxObject", 0, 0, sizeof(FxObject), FUN_00A12A50);
}

// FUNCTION: 0x00A12AF0 OC3Ent::Face::FxObject::`scalar deleting destructor'

// FUNCTION: 0x00A12B20
FxClass *FxObject::vf00()
{
    FxClass *type = g_fxObjectClass;
    if (!type)
        g_fxObjectClass = type = FxObject::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A12B40
void FxObject::vf04()
{
    FxClass *type = g_fxObjectClass;
    if (!type)
        g_fxObjectClass = type = FxObject::ConstructClassDesc();
    type->GetCurrentVersion();
}

// Folded with Stub::ClearDword_0x0 at 0x00451780.
FxDataContainer::FxDataContainer() : userData(0)
{
}

// Folded with Stub::CopyDword at 0x00A12A40.
FxDataContainer::FxDataContainer(const FxDataContainer &other) : userData(other.userData)
{
}

// Folded with Stub::NoOp at 0x005BDCF0.
FxAnimCurve::Key::~Key()
{
}

// Placed here so the only TU emitting FxObject::vftable and FxObject's scalar deleting
// destructor COMDAT (0x00A12AF0) sees inline FxObject::~FxObject().
// FUNCTION: 0x00A12F50
FxFaceGraphNodeLink::FxFaceGraphNodeLink(const FxFaceGraphNodeLink &other)
    : FxObject(other), FxDataContainer(other), nameA(other.nameA), node(other.node), nameB(other.nameB),
      linkFnType(other.linkFnType), list(other.list)
{
}

} // namespace Face
} // namespace OC3Ent
