#include "OC3Ent/Face/FxClampedLinearLinkFn.h"
#include "OC3Ent/Face/FxClass.h"

namespace OC3Ent
{
namespace Face
{

static FxObject *ReturnNullObject()
{
    return 0;
}

extern FxClass *g_fxLinkFnClass;
FxClass *CreateFxLinkFnClass();

FxClass *g_fxClampedLinearLinkFnClass;
FxClass *CreateFxClampedLinearLinkFnClass();

// FUNCTION: 0x00A107F0
FxClass *CreateFxClampedLinearLinkFnClass()
{
    return new FxClass("FxClampedLinearLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxClampedLinearLinkFn), ReturnNullObject);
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
    FxClass *type = g_fxClampedLinearLinkFnClass;
    if (!type)
        g_fxClampedLinearLinkFnClass = type = CreateFxClampedLinearLinkFnClass();
    return type;
}

// FUNCTION: 0x00A11600
void FxClampedLinearLinkFn::vf04()
{
    FxClass *type = g_fxClampedLinearLinkFnClass;
    if (!type)
        g_fxClampedLinearLinkFnClass = type = CreateFxClampedLinearLinkFnClass();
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

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxClampedLinearLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxClampedLinearLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxClampedLinearLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

int FxClampedLinearLinkFn::vf20()
{
    return 10;
}

} // namespace Face
} // namespace OC3Ent
