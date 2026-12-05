#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxClass.h"
#include <new>
#include "OC3Ent/Face/FxAnimGroup.h"
#include "OC3Ent/Face/FxArchive.h"

namespace OC3Ent
{
namespace Face
{

FxClass *g_fxAnimGroupClass;
extern FxClass *g_fxNamedObjectClass;

// FUNCTION: 0x00A0A0C0
void ConstructAtFxAnimGroup(FxAnimGroup *object)
{
    new (object) FxAnimGroup;
}

// FUNCTION: 0x00A0A110
void __fastcall DestroyFxAnimGroup(FxAnimGroup *group)
{
    group->FxAnimGroup::~FxAnimGroup();
}

// FUNCTION: 0x00A0CC20
FxAnimGroup::~FxAnimGroup()
{
}

// FUNCTION: 0x00A0CC80
FxAnimGroup::FxAnimGroup() : anims(0)
{
}

// FUNCTION: 0x00A0CCD0 OC3Ent::Face::FxAnimGroup::`scalar deleting destructor'

// FUNCTION: 0x00A0CFA0
FxObject *FUN_00A0CFA0()
{
    return new FxAnimGroup;
}

// FUNCTION: 0x00A0D1A0
FxClass *FUN_00A0D1A0()
{
    return new FxClass("FxAnimGroup", 0,
                       g_fxNamedObjectClass ? g_fxNamedObjectClass
                                            : (g_fxNamedObjectClass = FxNamedObject::ConstructClassDesc()),
                       sizeof(FxAnimGroup), FUN_00A0CFA0);
}

// FUNCTION: 0x00A0D230
FxClass *FxAnimGroup::vf00()
{
    FxClass *type = g_fxAnimGroupClass;
    if (!type)
        g_fxAnimGroupClass = type = FUN_00A0D1A0();
    return type;
}

// FUNCTION: 0x00A0D250
void FxAnimGroup::vf04()
{
    FxClass *type = g_fxAnimGroupClass;
    if (!type)
        g_fxAnimGroupClass = type = FUN_00A0D1A0();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A0D910
FxAnimGroup::FxAnimGroup(const FxAnimGroup &other) : FxNamedObject(other), anims(other.anims)
{
}

// FUNCTION: 0x00A0D980
FxAnimGroup &FxAnimGroup::operator=(const FxAnimGroup &other)
{
    if (this != &other)
    {
        FxNamedObject::operator=(other);
        anims = other.anims;
    }
    return *this;
}

// FUNCTION: 0x00A0DB50
void FxAnimGroup::Serialize(FxArchive &arc)
{
    FxNamedObject::Serialize(arc);
    arc.SerializeClassVersion("FxAnimGroup", 0, 0);
    anims.Serialize(arc);
}

} // namespace Face
} // namespace OC3Ent

OC3Ent::Face::FxName OC3Ent::Face::FxAnimGroup::Default;
