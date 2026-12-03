#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxCorrectiveLinkFn.h"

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

FxClass *g_fxCorrectiveLinkFnClass;
FxClass *CreateFxCorrectiveLinkFnClass();

// FUNCTION: 0x00A10760
FxClass *CreateFxCorrectiveLinkFnClass()
{
    return new FxClass("FxCorrectiveLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxCorrectiveLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A114A0
FxCorrectiveLinkFn::~FxCorrectiveLinkFn()
{
}

// FUNCTION: 0x00A11520
FxClass *FxCorrectiveLinkFn::vf00()
{
    FxClass *type = g_fxCorrectiveLinkFnClass;
    if (!type)
        g_fxCorrectiveLinkFnClass = type = CreateFxCorrectiveLinkFnClass();
    return type;
}

// FUNCTION: 0x00A11540
void FxCorrectiveLinkFn::vf04()
{
    FxClass *type = g_fxCorrectiveLinkFnClass;
    if (!type)
        g_fxCorrectiveLinkFnClass = type = CreateFxCorrectiveLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A121C0
FxCorrectiveLinkFn::FxCorrectiveLinkFn() : description(" x corrects for y ", -1)
{
    {
        FxName linkName("corrective");
        SetName(linkName);
    }
    {
        Param param = {"Correction Factor", 1.0f};
        extraParams.PushBack(param);
    }
    unk20 = 1;
}

// FUNCTION: 0x00A122A0 OC3Ent::Face::FxCorrectiveLinkFn::`scalar deleting destructor'

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxCorrectiveLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxCorrectiveLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxCorrectiveLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxCorrectiveLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

} // namespace Face
} // namespace OC3Ent

int OC3Ent::Face::FxCorrectiveLinkFn::vf20()
{
    return 9;
}
