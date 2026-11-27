#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxNamedObject.h"

namespace OC3Ent {
namespace Face {

extern FxClass* DAT_00C4BDA4;

extern FxClass* DAT_00C4BDA0;
FxClass* CreateFxObjectClass();
FxObject* FUN_00A12D50();

// FUNCTION: 0x00A12D20
void FxNamedObject::Serialize(FxArchive& arc)
{
    FxObject::Serialize(arc);
    arc.FUN_00A0F520("FxNamedObject", 0, 0);
    arc << name;
}

// FUNCTION: 0x00A12DC0
FxClass* CreateFxNamedObjectClass()
{
    return new FxClass("FxNamedObject", 0,
        DAT_00C4BDA0 ? DAT_00C4BDA0 : (DAT_00C4BDA0 = CreateFxObjectClass()),
        sizeof(FxNamedObject), FUN_00A12D50);
}

}
}
