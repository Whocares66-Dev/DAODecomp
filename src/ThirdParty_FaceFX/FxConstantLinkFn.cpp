#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxConstantLinkFn.h"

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

FxClass *g_fxConstantLinkFnClass;
FxClass *CreateFxConstantLinkFnClass();

// FUNCTION: 0x00A106D0
FxClass *CreateFxConstantLinkFnClass()
{
    return new FxClass("FxConstantLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxConstantLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A113E0
FxConstantLinkFn::~FxConstantLinkFn()
{
}

// FUNCTION: 0x00A11460
FxClass *FxConstantLinkFn::vf00()
{
    FxClass *type = g_fxConstantLinkFnClass;
    if (!type)
        g_fxConstantLinkFnClass = type = CreateFxConstantLinkFnClass();
    return type;
}

// FUNCTION: 0x00A11480
void FxConstantLinkFn::vf04()
{
    FxClass *type = g_fxConstantLinkFnClass;
    if (!type)
        g_fxConstantLinkFnClass = type = CreateFxConstantLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A120D0
FxConstantLinkFn::FxConstantLinkFn() : description(" y = c ", -1)
{
    {
        FxName linkName("constant");
        SetName(linkName);
    }
    {
        Param param = {"c", 1.0f};
        extraParams.PushBack(param);
    }
}

// FUNCTION: 0x00A121A0 OC3Ent::Face::FxConstantLinkFn::`scalar deleting destructor'

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxConstantLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxConstantLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxConstantLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxConstantLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

} // namespace Face
} // namespace OC3Ent
