#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxCubicLinkFn.h"

namespace Stub { OC3Ent::Face::FxObject* ReturnZero(); }

namespace OC3Ent {
namespace Face {

extern FxClass* DAT_00C4BD6C;
FxClass* CreateFxLinkFnClass();

extern FxClass* DAT_00C4BD80;
FxClass* CreateFxCubicLinkFnClass();

// FUNCTION: 0x00A10FD0
FxCubicLinkFn::~FxCubicLinkFn()
{
}

// FUNCTION: 0x00A11CB0
FxCubicLinkFn::FxCubicLinkFn()
    : description(" y = a * x ^3 ", -1)
{
    {
        FxName linkName("cubic");
        SetName(linkName);
    }
    {
        Param param = { "a", 1.0f };
        extraParams.PushBack(param);
    }
}

// FUNCTION: 0x00A11D80 OC3Ent::Face::FxCubicLinkFn::`scalar deleting destructor'

}
}
