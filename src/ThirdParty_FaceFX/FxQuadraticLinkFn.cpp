#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxQuadraticLinkFn.h"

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

FxClass *g_fxQuadraticLinkFnClass;
FxClass *CreateFxQuadraticLinkFnClass();

// FUNCTION: 0x00A10370
FxClass *CreateFxQuadraticLinkFnClass()
{
    return new FxClass("FxQuadraticLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxQuadraticLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A10F10
FxQuadraticLinkFn::~FxQuadraticLinkFn()
{
}

// FUNCTION: 0x00A10F90
FxClass *FxQuadraticLinkFn::vf00()
{
    FxClass *type = g_fxQuadraticLinkFnClass;
    if (!type)
        g_fxQuadraticLinkFnClass = type = CreateFxQuadraticLinkFnClass();
    return type;
}

// FUNCTION: 0x00A10FB0
void FxQuadraticLinkFn::vf04()
{
    FxClass *type = g_fxQuadraticLinkFnClass;
    if (!type)
        g_fxQuadraticLinkFnClass = type = CreateFxQuadraticLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A11BC0
FxQuadraticLinkFn::FxQuadraticLinkFn() : description(" y = a * x ^2 ", -1)
{
    {
        FxName linkName("quadratic");
        SetName(linkName);
    }
    {
        Param param = {"a", 1.0f};
        extraParams.PushBack(param);
    }
}

// FUNCTION: 0x00A11C90 OC3Ent::Face::FxQuadraticLinkFn::`scalar deleting destructor'

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxQuadraticLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxQuadraticLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxQuadraticLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxQuadraticLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

} // namespace Face
} // namespace OC3Ent

// the exe folds this trivial body with Stub::ReturnTwo (0x004CCAE0)
int OC3Ent::Face::FxQuadraticLinkFn::vf20()
{
    return 2;
}
