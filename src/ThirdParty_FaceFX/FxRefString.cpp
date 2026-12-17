#include "OC3Ent/Face/FxRefString.h"
#include "OC3Ent/Face/FxClass.h"

namespace OC3Ent
{
namespace Face
{

extern FxClass *g_fxRefObjectClass;

FxClass *g_fxRefStringClass;

// FUNCTION: 0x00A0FFC0
FxObject *FxRefString::CreateObject()
{
    return new FxRefString;
}

// FUNCTION: 0x00A10030
FxClass *FxRefString::ConstructClassDesc()
{
    return new FxClass("FxRefString", 0,
                       g_fxRefObjectClass ? g_fxRefObjectClass
                                          : (g_fxRefObjectClass = FxRefObject::ConstructClassDesc()),
                       sizeof(FxRefString), FxRefString::CreateObject);
}

// FUNCTION: 0x00A0FEA0
FxRefString::FxRefString()
{
}

// FUNCTION: 0x00A0FEF0
FxRefString::FxRefString(const char *str) : string(str, (unsigned int)-1)
{
}

// FUNCTION: 0x00A0FF50
FxRefString::~FxRefString()
{
}

// FUNCTION: 0x00A100C0 OC3Ent::Face::FxRefString::`scalar deleting destructor'

// FUNCTION: 0x00A100E0
FxClass *FxRefString::vf00()
{
    FxClass *type = g_fxRefStringClass;
    if (!type)
        g_fxRefStringClass = type = FxRefString::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A10100
void FxRefString::vf04()
{
    FxClass *type = g_fxRefStringClass;
    if (!type)
        g_fxRefStringClass = type = FxRefString::ConstructClassDesc();
    type->GetCurrentVersion();
}

} // namespace Face
} // namespace OC3Ent
