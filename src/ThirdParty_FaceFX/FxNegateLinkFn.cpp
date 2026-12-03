#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxNegateLinkFn.h"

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

FxClass *g_fxNegateLinkFnClass;
FxClass *CreateFxNegateLinkFnClass();

// FUNCTION: 0x00A10520
FxClass *CreateFxNegateLinkFnClass()
{
    return new FxClass("FxNegateLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxNegateLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A11170
FxNegateLinkFn::~FxNegateLinkFn()
{
}

// FUNCTION: 0x00A11210
FxClass *FxNegateLinkFn::vf00()
{
    FxClass *type = g_fxNegateLinkFnClass;
    if (!type)
        g_fxNegateLinkFnClass = type = CreateFxNegateLinkFnClass();
    return type;
}

// FUNCTION: 0x00A11230
void FxNegateLinkFn::vf04()
{
    FxClass *type = g_fxNegateLinkFnClass;
    if (!type)
        g_fxNegateLinkFnClass = type = CreateFxNegateLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A11E90
FxNegateLinkFn::FxNegateLinkFn() : description(" y = - x ", -1)
{
    FxName linkName("negate");
    SetName(linkName);
}

// FUNCTION: 0x00A11F30 OC3Ent::Face::FxNegateLinkFn::`scalar deleting destructor'

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxNegateLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxNegateLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxNegateLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxNegateLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

} // namespace Face
} // namespace OC3Ent

int OC3Ent::Face::FxNegateLinkFn::vf20()
{
    return 5;
}
