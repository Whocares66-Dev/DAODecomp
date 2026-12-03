#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxInverseLinkFn.h"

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

FxClass *g_fxInverseLinkFnClass;
FxClass *CreateFxInverseLinkFnClass();

// FUNCTION: 0x00A105B0
FxClass *CreateFxInverseLinkFnClass()
{
    return new FxClass("FxInverseLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxInverseLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A11250
FxInverseLinkFn::~FxInverseLinkFn()
{
}

// FUNCTION: 0x00A112D0
FxClass *FxInverseLinkFn::vf00()
{
    FxClass *type = g_fxInverseLinkFnClass;
    if (!type)
        g_fxInverseLinkFnClass = type = CreateFxInverseLinkFnClass();
    return type;
}

// FUNCTION: 0x00A112F0
void FxInverseLinkFn::vf04()
{
    FxClass *type = g_fxInverseLinkFnClass;
    if (!type)
        g_fxInverseLinkFnClass = type = CreateFxInverseLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A11F50
FxInverseLinkFn::FxInverseLinkFn() : description(" y = 1 / x ", -1)
{
    FxName linkName("inverse");
    SetName(linkName);
}

// FUNCTION: 0x00A11FF0 OC3Ent::Face::FxInverseLinkFn::`scalar deleting destructor'

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxInverseLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxInverseLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxInverseLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxInverseLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

int FxInverseLinkFn::vf20()
{
    return 6;
}

} // namespace Face
} // namespace OC3Ent
