#include <new>
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxBone.h"
#include "OC3Ent/Face/FxClass.h"

namespace OC3Ent
{
namespace Face
{

extern FxClass *DAT_00C4BDA4;
FxObject *FUN_00A149D0();

FxClass *g_fxBoneClass;
FxClass *CreateFxBoneClass();

// FUNCTION: 0x00A148D0
inline FxBone::FxBone() : position(0.0f, 0.0f, 0.0f), scale(0.0f, 0.0f, 0.0f)
{
}

// FUNCTION: 0x00A14910
FxBone::FxBone(const FxName &name, const FxVec3 &position, const FxQuat &rotation, const FxVec3 &scale)
    : FxNamedObject(name), position(position), rotation(rotation), scale(scale)
{
}

// FUNCTION: 0x00A14970
FxBone::~FxBone()
{
}

// FUNCTION: 0x00A14980
void FxBone::Serialize(FxArchive &arc)
{
    FxNamedObject::Serialize(arc);
    arc.FUN_00A0F520("FxBone", 0, 0);
    arc << position << rotation << scale;
}

// Allocates and initializes a bone.
// FUNCTION: 0x00A149D0
FxObject *FUN_00A149D0()
{
    return new FxBone;
}

// FUNCTION: 0x00A14A50
FxClass *CreateFxBoneClass()
{
    return new FxClass("FxBone", 0, DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = FxNamedObject::ConstructClassDesc()),
                       sizeof(FxBone), FUN_00A149D0);
}

// FUNCTION: 0x00A14AE0 OC3Ent::Face::FxBone::`scalar deleting destructor'

// FUNCTION: 0x00A14B10
FxClass *FxBone::vf00()
{
    FxClass *type = g_fxBoneClass;
    if (!type)
        g_fxBoneClass = type = CreateFxBoneClass();
    return type;
}

// FUNCTION: 0x00A14B30
void FxBone::vf04()
{
    FxClass *type = g_fxBoneClass;
    if (!type)
        g_fxBoneClass = type = CreateFxBoneClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A14B50
FxBone::FxBone(const FxBone &other)
    : FxNamedObject(other), position(other.position), rotation(other.rotation), scale(other.scale)
{
}

// FUNCTION: 0x00A1C510
FxArchive &operator<<(FxArchive &arc, FxQuat &quat)
{
    return arc.FUN_00A0E3C0(quat.w).FUN_00A0E3C0(quat.x).FUN_00A0E3C0(quat.y).FUN_00A0E3C0(quat.z);
}

// FUNCTION: 0x00A1C540
FxArchive &operator<<(FxArchive &arc, FxVec3 &vector)
{
    return arc.FUN_00A0E3C0(vector.x).FUN_00A0E3C0(vector.y).FUN_00A0E3C0(vector.z);
}

} // namespace Face
} // namespace OC3Ent
