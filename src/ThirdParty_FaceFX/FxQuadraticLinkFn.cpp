#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxQuadraticLinkFn.h"

namespace Stub { OC3Ent::Face::FxObject* ReturnZero(); }

namespace OC3Ent {
namespace Face {

extern FxClass* DAT_00C4BD6C;
FxClass* CreateFxLinkFnClass();

extern FxClass* DAT_00C4BD7C;
FxClass* CreateFxQuadraticLinkFnClass();

// FUNCTION: 0x00A10F10
FxQuadraticLinkFn::~FxQuadraticLinkFn()
{
}

// FUNCTION: 0x00A11BC0
FxQuadraticLinkFn::FxQuadraticLinkFn()
    : description(" y = a * x ^2 ", -1)
{
    {
        FxName linkName("quadratic");
        SetName(linkName);
    }
    {
        Param param = { "a", 1.0f };
        extraParams.PushBack(param);
    }
}

}
}
