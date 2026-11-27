#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxOneClampLinkFn.h"

namespace Stub { OC3Ent::Face::FxObject* ReturnZero(); }

namespace OC3Ent {
namespace Face {

extern FxClass* DAT_00C4BD6C;
FxClass* CreateFxLinkFnClass();

extern FxClass* DAT_00C4BD90;
FxClass* CreateFxOneClampLinkFnClass();

// FUNCTION: 0x00A11310
FxOneClampLinkFn::~FxOneClampLinkFn()
{
}

// FUNCTION: 0x00A12010
FxOneClampLinkFn::FxOneClampLinkFn()
    : description(" y = [1 if x <= 1] or [1 / x if x > 1) ", -1)
{
    FxName linkName("oneclamp");
    SetName(linkName);
}

// FUNCTION: 0x00A120B0 OC3Ent::Face::FxOneClampLinkFn::`scalar deleting destructor'

}
}
