#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxNullLinkFn.h"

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

FxClass *g_fxNullLinkFnClass;
FxClass *CreateFxNullLinkFnClass();

// FUNCTION: 0x00A10250
FxClass *CreateFxNullLinkFnClass()
{
    return new FxClass("FxNullLinkFn", 0, g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxNullLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A10D90
FxNullLinkFn::~FxNullLinkFn()
{
}

// FUNCTION: 0x00A10E10
FxClass *FxNullLinkFn::vf00()
{
    FxClass *type = g_fxNullLinkFnClass;
    if (!type)
        g_fxNullLinkFnClass = type = CreateFxNullLinkFnClass();
    return type;
}

// FUNCTION: 0x00A10E30
void FxNullLinkFn::vf04()
{
    FxClass *type = g_fxNullLinkFnClass;
    if (!type)
        g_fxNullLinkFnClass = type = CreateFxNullLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A11050
float FxNullLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

// FUNCTION: 0x00A111F0
FxString &FxNullLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// FUNCTION: 0x00A119D0
FxNullLinkFn::FxNullLinkFn(const char *name) : description(" This link function type has been deprecated. ", -1)
{
    SetName(name);
}

// FUNCTION: 0x00A11A70 OC3Ent::Face::FxNullLinkFn::`scalar deleting destructor'

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxNullLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxNullLinkFn::vf14()
{
    return extraParams.count;
}

int FxNullLinkFn::vf20()
{
    return 0;
}

} // namespace Face
} // namespace OC3Ent
