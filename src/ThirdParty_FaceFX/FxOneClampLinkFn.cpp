#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxOneClampLinkFn.h"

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

FxClass *g_fxOneClampLinkFnClass;
FxClass *CreateFxOneClampLinkFnClass();

// FUNCTION: 0x00A10640
FxClass *CreateFxOneClampLinkFnClass()
{
    return new FxClass("FxOneClampLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxOneClampLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A11310
FxOneClampLinkFn::~FxOneClampLinkFn()
{
}

// FUNCTION: 0x00A113A0
FxClass *FxOneClampLinkFn::vf00()
{
    FxClass *type = g_fxOneClampLinkFnClass;
    if (!type)
        g_fxOneClampLinkFnClass = type = CreateFxOneClampLinkFnClass();
    return type;
}

// FUNCTION: 0x00A113C0
void FxOneClampLinkFn::vf04()
{
    FxClass *type = g_fxOneClampLinkFnClass;
    if (!type)
        g_fxOneClampLinkFnClass = type = CreateFxOneClampLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A12010
FxOneClampLinkFn::FxOneClampLinkFn() : description(" y = [1 if x <= 1] or [1 / x if x > 1) ", -1)
{
    FxName linkName("oneclamp");
    SetName(linkName);
}

// FUNCTION: 0x00A120B0 OC3Ent::Face::FxOneClampLinkFn::`scalar deleting destructor'

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxOneClampLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxOneClampLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxOneClampLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxOneClampLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

} // namespace Face
} // namespace OC3Ent
