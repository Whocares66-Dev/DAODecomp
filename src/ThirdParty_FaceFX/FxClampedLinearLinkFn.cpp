#include "OC3Ent/Face/FxClampedLinearLinkFn.h"
#include "OC3Ent/Face/FxClass.h"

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

extern FxClass *DAT_00C4BD9C;
FxClass *CreateFxClampedLinearLinkFnClass();

// FUNCTION: 0x00A107F0
FxClass *CreateFxClampedLinearLinkFnClass()
{
    return new FxClass("FxClampedLinearLinkFn", 0, DAT_00C4BD6C ? DAT_00C4BD6C : (DAT_00C4BD6C = CreateFxLinkFnClass()),
                       sizeof(FxClampedLinearLinkFn), Stub::ReturnZero);
}

// FUNCTION: 0x00A11390
const FxString &FxClampedLinearLinkFn::vf10() const
{
    return description;
}

// FUNCTION: 0x00A11560
FxClampedLinearLinkFn::~FxClampedLinearLinkFn()
{
}

// FUNCTION: 0x00A115E0
FxClass *FxClampedLinearLinkFn::vf00()
{
    FxClass *type = DAT_00C4BD9C;
    if (!type)
        DAT_00C4BD9C = type = CreateFxClampedLinearLinkFnClass();
    return type;
}

// FUNCTION: 0x00A11600
void FxClampedLinearLinkFn::vf04()
{
    FxClass *type = DAT_00C4BD9C;
    if (!type)
        DAT_00C4BD9C = type = CreateFxClampedLinearLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A122C0
FxClampedLinearLinkFn::FxClampedLinearLinkFn() : description(" y = m * x ", -1)
{
    {
        FxName linkName("clamped linear");
        SetName(linkName);
    }
    extraParams.Reserve(4);
    {
        Param param = {"m", 1.0f};
        extraParams.PushBack(param);
    }
    {
        Param param = {"clampx", 0.0f};
        extraParams.PushBack(param);
    }
    {
        Param param = {"clampy", 0.0f};
        extraParams.PushBack(param);
    }
    {
        Param param = {"clampdir", 1.0f};
        extraParams.PushBack(param);
    }
}

// FUNCTION: 0x00A12430 OC3Ent::Face::FxClampedLinearLinkFn::`scalar deleting destructor'

} // namespace Face
} // namespace OC3Ent
