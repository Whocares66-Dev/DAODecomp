#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxOneClampLinkFn.h"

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

FxClass *g_fxOneClampLinkFnClass;
FxClass *CreateFxOneClampLinkFnClass();

// FUNCTION: 0x00A10640
FxClass *CreateFxOneClampLinkFnClass()
{
    return new FxClass("FxOneClampLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxOneClampLinkFn), Stub::ReturnZero);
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

} // namespace Face
} // namespace OC3Ent
