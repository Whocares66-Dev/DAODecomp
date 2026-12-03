#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxCubicLinkFn.h"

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

FxClass *g_fxCubicLinkFnClass;
FxClass *CreateFxCubicLinkFnClass();

// FUNCTION: 0x00A10400
FxClass *CreateFxCubicLinkFnClass()
{
    return new FxClass("FxCubicLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxCubicLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A10FD0
FxCubicLinkFn::~FxCubicLinkFn()
{
}

// FUNCTION: 0x00A11060
FxClass *FxCubicLinkFn::vf00()
{
    FxClass *type = g_fxCubicLinkFnClass;
    if (!type)
        g_fxCubicLinkFnClass = type = CreateFxCubicLinkFnClass();
    return type;
}

// FUNCTION: 0x00A11080
void FxCubicLinkFn::vf04()
{
    FxClass *type = g_fxCubicLinkFnClass;
    if (!type)
        g_fxCubicLinkFnClass = type = CreateFxCubicLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A11CB0
FxCubicLinkFn::FxCubicLinkFn() : description(" y = a * x ^3 ", -1)
{
    {
        FxName linkName("cubic");
        SetName(linkName);
    }
    {
        Param param = {"a", 1.0f};
        extraParams.PushBack(param);
    }
}

// FUNCTION: 0x00A11D80 OC3Ent::Face::FxCubicLinkFn::`scalar deleting destructor'

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxCubicLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxCubicLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxCubicLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxCubicLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

} // namespace Face
} // namespace OC3Ent

int OC3Ent::Face::FxCubicLinkFn::vf20()
{
    return 3;
}
