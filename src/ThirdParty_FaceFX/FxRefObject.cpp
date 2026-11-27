#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxRefObject.h"

namespace OC3Ent {
namespace Face {

extern FxClass* DAT_00C4BDA0;
FxClass* CreateFxObjectClass();
FxObject* FUN_00A17C30();

extern FxClass* DAT_00C4BDD4;
FxClass* CreateFxRefObjectClass();

// FUNCTION: 0x00A17CB0
FxClass* CreateFxRefObjectClass()
{
    return new FxClass("FxRefObject", 0,
        DAT_00C4BDA0 ? DAT_00C4BDA0 : (DAT_00C4BDA0 = CreateFxObjectClass()),
        sizeof(FxRefObject), FUN_00A17C30);
}

}
}
