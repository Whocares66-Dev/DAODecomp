#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxLinearLinkFn.h"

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

FxClass *g_fxLinearLinkFnClass;
FxClass *CreateFxLinearLinkFnClass();

// FUNCTION: 0x00A102E0
FxClass *CreateFxLinearLinkFnClass()
{
    return new FxClass("FxLinearLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxLinearLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A10E50
FxLinearLinkFn::~FxLinearLinkFn()
{
}

// FUNCTION: 0x00A10ED0
FxClass *FxLinearLinkFn::vf00()
{
    FxClass *type = g_fxLinearLinkFnClass;
    if (!type)
        g_fxLinearLinkFnClass = type = CreateFxLinearLinkFnClass();
    return type;
}

// FUNCTION: 0x00A10EF0
void FxLinearLinkFn::vf04()
{
    FxClass *type = g_fxLinearLinkFnClass;
    if (!type)
        g_fxLinearLinkFnClass = type = CreateFxLinearLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A11A90
FxLinearLinkFn::FxLinearLinkFn() : description(" y = m * x + b ", -1)
{
    {
        FxName linkName("linear");
        SetName(linkName);
    }
    extraParams.Reserve(2);
    {
        Param param = {"m", 1.0f};
        extraParams.PushBack(param);
    }
    {
        Param param = {"b", 0.0f};
        extraParams.PushBack(param);
    }
}

// FUNCTION: 0x00A11BA0 OC3Ent::Face::FxLinearLinkFn::`scalar deleting destructor'

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxLinearLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxLinearLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxLinearLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxLinearLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

} // namespace Face
} // namespace OC3Ent

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int OC3Ent::Face::FxLinearLinkFn::vf20()
{
    return 1;
}
