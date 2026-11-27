#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxBone.h"
#include "OC3Ent/Face/FxClass.h"
#include <string.h>

namespace OC3Ent {
namespace Face {

FxArchive& SerializeVector(FxArchive& arc, float* values);
FxArchive& SerializeQuaternion(FxArchive& arc, float* values);

extern FxClass* DAT_00C4BDA4;
FxClass* CreateFxNamedObjectClass();
FxObject* FUN_00A149D0();

extern FxClass* DAT_00C4BDB4;
FxClass* CreateFxBoneClass();

// FUNCTION: 0x00A14910
FxBone::FxBone(const FxName& name, const float* translation, const float* rotation, const float* scale)
    : FxNamedObject(name)
{
    memcpy(field8, translation, sizeof(field8));
    memcpy(field14, rotation, sizeof(field14));
    memcpy(field24, scale, sizeof(field24));
}

// FUNCTION: 0x00A14980
void FxBone::Serialize(FxArchive& arc)
{
    FxNamedObject::Serialize(arc);
    arc.FUN_00A0F520("FxBone", 0, 0);
    SerializeVector(SerializeQuaternion(SerializeVector(arc, field8), field14), field24);
}

// FUNCTION: 0x00A14A50
FxClass* CreateFxBoneClass()
{
    return new FxClass("FxBone", 0,
        DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = CreateFxNamedObjectClass()),
        sizeof(FxBone), FUN_00A149D0);
}

// FUNCTION: 0x00A14B10
FxClass* FxBone::vf00()
{
    FxClass* type = DAT_00C4BDB4;
    if (!type)
        DAT_00C4BDB4 = type = CreateFxBoneClass();
    return type;
}

}
}
