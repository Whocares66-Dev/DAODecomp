#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxCubicLinkFn.h"

namespace Stub
{
OC3Ent::Face::FxObject *ReturnZero();
}

namespace OC3Ent
{
namespace Face
{

extern FxClass *g_fxLinkFnClass;
FxClass *CreateFxLinkFnClass();

FxClass *g_fxCubicLinkFnClass;
FxClass *CreateFxCubicLinkFnClass();

// FUNCTION: 0x00A10400
FxClass *CreateFxCubicLinkFnClass()
{
    return new FxClass("FxCubicLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxCubicLinkFn), Stub::ReturnZero);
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

} // namespace Face
} // namespace OC3Ent

int OC3Ent::Face::FxCubicLinkFn::vf20()
{
    return 3;
}
