#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxSqrtLinkFn.h"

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

FxClass *g_fxSqrtLinkFnClass;
FxClass *CreateFxSqrtLinkFnClass();

// FUNCTION: 0x00A10490
FxClass *CreateFxSqrtLinkFnClass()
{
    return new FxClass("FxSqrtLinkFn", 0, g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxSqrtLinkFn), Stub::ReturnZero);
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

} // namespace Face
} // namespace OC3Ent
