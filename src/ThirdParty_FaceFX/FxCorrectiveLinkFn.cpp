#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxCorrectiveLinkFn.h"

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

FxClass *DAT_00C4BD98;
FxClass *CreateFxCorrectiveLinkFnClass();

// FUNCTION: 0x00A10760
FxClass *CreateFxCorrectiveLinkFnClass()
{
    return new FxClass("FxCorrectiveLinkFn", 0, DAT_00C4BD6C ? DAT_00C4BD6C : (DAT_00C4BD6C = CreateFxLinkFnClass()),
                       sizeof(FxCorrectiveLinkFn), Stub::ReturnZero);
}

// FUNCTION: 0x00A114A0
FxCorrectiveLinkFn::~FxCorrectiveLinkFn()
{
}

// FUNCTION: 0x00A11520
FxClass *FxCorrectiveLinkFn::vf00()
{
    FxClass *type = DAT_00C4BD98;
    if (!type)
        DAT_00C4BD98 = type = CreateFxCorrectiveLinkFnClass();
    return type;
}

// FUNCTION: 0x00A11540
void FxCorrectiveLinkFn::vf04()
{
    FxClass *type = DAT_00C4BD98;
    if (!type)
        DAT_00C4BD98 = type = CreateFxCorrectiveLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A121C0
FxCorrectiveLinkFn::FxCorrectiveLinkFn() : description(" x corrects for y ", -1)
{
    {
        FxName linkName("corrective");
        SetName(linkName);
    }
    {
        Param param = {"Correction Factor", 1.0f};
        extraParams.PushBack(param);
    }
    unk20 = 1;
}

// FUNCTION: 0x00A122A0 OC3Ent::Face::FxCorrectiveLinkFn::`scalar deleting destructor'

} // namespace Face
} // namespace OC3Ent

int OC3Ent::Face::FxCorrectiveLinkFn::vf20()
{
    return 9;
}
