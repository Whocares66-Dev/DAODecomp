#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxNegateLinkFn.h"

namespace Stub
{
OC3Ent::Face::FxObject *ReturnZero();
}

namespace OC3Ent
{
namespace Face
{

extern FxClass *DAT_00C4BD6C;
FxClass *CreateFxLinkFnClass();

FxClass *DAT_00C4BD88;
FxClass *CreateFxNegateLinkFnClass();

// FUNCTION: 0x00A10520
FxClass *CreateFxNegateLinkFnClass()
{
    return new FxClass("FxNegateLinkFn", 0, DAT_00C4BD6C ? DAT_00C4BD6C : (DAT_00C4BD6C = CreateFxLinkFnClass()),
                       sizeof(FxNegateLinkFn), Stub::ReturnZero);
}

// FUNCTION: 0x00A11170
FxNegateLinkFn::~FxNegateLinkFn()
{
}

// FUNCTION: 0x00A11210
FxClass *FxNegateLinkFn::vf00()
{
    FxClass *type = DAT_00C4BD88;
    if (!type)
        DAT_00C4BD88 = type = CreateFxNegateLinkFnClass();
    return type;
}

// FUNCTION: 0x00A11230
void FxNegateLinkFn::vf04()
{
    FxClass *type = DAT_00C4BD88;
    if (!type)
        DAT_00C4BD88 = type = CreateFxNegateLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A11E90
FxNegateLinkFn::FxNegateLinkFn() : description(" y = - x ", -1)
{
    FxName linkName("negate");
    SetName(linkName);
}

// FUNCTION: 0x00A11F30 OC3Ent::Face::FxNegateLinkFn::`scalar deleting destructor'

} // namespace Face
} // namespace OC3Ent

int OC3Ent::Face::FxNegateLinkFn::vf20()
{
    return 5;
}
