#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxNullLinkFn.h"

namespace Stub { OC3Ent::Face::FxObject* ReturnZero(); }

namespace OC3Ent {
namespace Face {

extern FxClass* DAT_00C4BD6C;
FxClass* CreateFxLinkFnClass();

extern FxClass* DAT_00C4BD74;
FxClass* CreateFxNullLinkFnClass();

// FUNCTION: 0x00A11050
float FxNullLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

// FUNCTION: 0x00A111F0
FxString& FxNullLinkFn::vf18(unsigned int index)
{
    FxName* name = &extraParams.data[index].name;
    FxString& string = name->GetAsString();
    return string;
}

// FUNCTION: 0x00A119D0
FxNullLinkFn::FxNullLinkFn(const char* name)
    : description(" This link function type has been deprecated. ", -1)
{
    SetName(name);
}

// FUNCTION: 0x00A11A70 OC3Ent::Face::FxNullLinkFn::`scalar deleting destructor'

}
}
