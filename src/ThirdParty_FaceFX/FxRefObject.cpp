#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxRefObject.h"

namespace OC3Ent
{
namespace Face
{

extern FxClass *g_fxObjectClass;
FxObject *CreateFxRefObject();

FxClass *g_fxRefObjectClass;

// FUNCTION: 0x00A17C00
inline FxRefObject::FxRefObject() : referenceCount(0)
{
}

// FUNCTION: 0x00A17C20
inline FxRefObject::~FxRefObject()
{
}

// FUNCTION: 0x00A17C30
FxObject *CreateFxRefObject()
{
    return new FxRefObject;
}

// FUNCTION: 0x00A17CB0
FxClass *FxRefObject::ConstructClassDesc()
{
    return new FxClass("FxRefObject", 0,
                       g_fxObjectClass ? g_fxObjectClass : (g_fxObjectClass = FxObject::ConstructClassDesc()),
                       sizeof(FxRefObject), CreateFxRefObject);
}

// FUNCTION: 0x00A17D40 OC3Ent::Face::FxRefObject::`scalar deleting destructor'

// FUNCTION: 0x00A17D70
FxClass *FxRefObject::vf00()
{
    FxClass *type = g_fxRefObjectClass;
    if (!type)
        g_fxRefObjectClass = type = FxRefObject::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A17D90
void FxRefObject::vf04()
{
    FxClass *type = g_fxRefObjectClass;
    if (!type)
        g_fxRefObjectClass = type = FxRefObject::ConstructClassDesc();
    type->GetCurrentVersion();
}

// Slot 3: the exe shares this empty body with the other one-argument no-ops (0x00455850).
void FxRefObject::Serialize(FxArchive &)
{
}

} // namespace Face
} // namespace OC3Ent
