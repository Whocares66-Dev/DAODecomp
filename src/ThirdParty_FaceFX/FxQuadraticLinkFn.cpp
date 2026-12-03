#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxQuadraticLinkFn.h"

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

FxClass *g_fxQuadraticLinkFnClass;
FxClass *CreateFxQuadraticLinkFnClass();

// FUNCTION: 0x00A10370
FxClass *CreateFxQuadraticLinkFnClass()
{
    return new FxClass("FxQuadraticLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxQuadraticLinkFn), Stub::ReturnZero);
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

} // namespace Face
} // namespace OC3Ent

// the exe folds this trivial body with Stub::ReturnTwo (0x004CCAE0)
int OC3Ent::Face::FxQuadraticLinkFn::vf20()
{
    return 2;
}
