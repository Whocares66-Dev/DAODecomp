#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxLinearLinkFn.h"

namespace Stub { OC3Ent::Face::FxObject* ReturnZero(); }

namespace OC3Ent {
namespace Face {

extern FxClass* DAT_00C4BD6C;
FxClass* CreateFxLinkFnClass();

extern FxClass* DAT_00C4BD78;
FxClass* CreateFxLinearLinkFnClass();

// FUNCTION: 0x00A10E50
FxLinearLinkFn::~FxLinearLinkFn()
{
}

// FUNCTION: 0x00A11A90
FxLinearLinkFn::FxLinearLinkFn()
    : description(" y = m * x + b ", -1)
{
    {
        FxName linkName("linear");
        SetName(linkName);
    }
    extraParams.Reserve(2);
    {
        Param param = { "m", 1.0f };
        extraParams.PushBack(param);
    }
    {
        Param param = { "b", 0.0f };
        extraParams.PushBack(param);
    }
}

}
}
