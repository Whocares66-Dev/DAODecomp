#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxSqrtLinkFn.h"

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

FxClass *g_fxSqrtLinkFnClass;
FxClass *CreateFxSqrtLinkFnClass();

// FUNCTION: 0x00A10490
FxClass *CreateFxSqrtLinkFnClass()
{
    return new FxClass("FxSqrtLinkFn", 0, g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxSqrtLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A110A0
FxSqrtLinkFn::~FxSqrtLinkFn()
{
}

// FUNCTION: 0x00A11130
FxClass *FxSqrtLinkFn::vf00()
{
    FxClass *type = g_fxSqrtLinkFnClass;
    if (!type)
        g_fxSqrtLinkFnClass = type = CreateFxSqrtLinkFnClass();
    return type;
}

// FUNCTION: 0x00A11150
void FxSqrtLinkFn::vf04()
{
    FxClass *type = g_fxSqrtLinkFnClass;
    if (!type)
        g_fxSqrtLinkFnClass = type = CreateFxSqrtLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A11DA0
FxSqrtLinkFn::FxSqrtLinkFn() : description(" y = a * sqrt( x ) ", -1)
{
    {
        FxName linkName("square root");
        SetName(linkName);
    }
    {
        Param param = {"a", 1.0f};
        extraParams.PushBack(param);
    }
}

// FUNCTION: 0x00A11E70 OC3Ent::Face::FxSqrtLinkFn::`scalar deleting destructor'

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxSqrtLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxSqrtLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxSqrtLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxSqrtLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

int FxSqrtLinkFn::vf20()
{
    return 4;
}

} // namespace Face
} // namespace OC3Ent
