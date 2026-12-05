#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxNamedObject.h"

namespace OC3Ent
{
namespace Face
{

FxClass *g_fxNamedObjectClass;

extern FxClass *g_fxObjectClass;
FxObject *FUN_00A12D50();

// FUNCTION: 0x00A12B60
FxNamedObject::FxNamedObject() : name(FxName::NullName)
{
}

// FUNCTION: 0x00A12BC0
FxNamedObject::FxNamedObject(const FxNamedObject &other)
{
    name = other.name;
}

// FUNCTION: 0x00A12C30
FxNamedObject::FxNamedObject(const FxName &value) : name(value)
{
}

// FUNCTION: 0x00A12C90
FxNamedObject::~FxNamedObject()
{
}

// FUNCTION: 0x00A12CF0
FxNamedObject &FxNamedObject::operator=(const FxNamedObject &other)
{
    if (this != &other)
        name = other.name;
    return *this;
}

// FUNCTION: 0x00A12D10
void FxNamedObject::SetName(const FxName &value)
{
    name = value;
}

// FUNCTION: 0x00A12D20
void FxNamedObject::Serialize(FxArchive &arc)
{
    FxObject::Serialize(arc);
    arc.SerializeClassVersion("FxNamedObject", 0, 0);
    arc << name;
}

// FUNCTION: 0x00A12D50
FxObject *FUN_00A12D50()
{
    return new FxNamedObject;
}

// FUNCTION: 0x00A12DC0
FxClass *FxNamedObject::ConstructClassDesc()
{
    return new FxClass("FxNamedObject", 0,
                       g_fxObjectClass ? g_fxObjectClass : (g_fxObjectClass = FxObject::ConstructClassDesc()),
                       sizeof(FxNamedObject), FUN_00A12D50);
}

// FUNCTION: 0x00A12E50 OC3Ent::Face::FxNamedObject::`scalar deleting destructor'

// FUNCTION: 0x00A12E70
FxClass *FxNamedObject::vf00()
{
    FxClass *type = g_fxNamedObjectClass;
    if (!type)
        g_fxNamedObjectClass = type = FxNamedObject::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A12E90
void FxNamedObject::vf04()
{
    FxClass *type = g_fxNamedObjectClass;
    if (!type)
        g_fxNamedObjectClass = type = FxNamedObject::ConstructClassDesc();
    type->GetCurrentVersion();
}

} // namespace Face
} // namespace OC3Ent
