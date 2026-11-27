#include "OC3Ent/Face/FxRefString.h"
#include "OC3Ent/Face/FxRefString.h"

namespace OC3Ent {
namespace Face {

// FUNCTION: 0x00A0FEA0
FxRefString::FxRefString()
{
}

// FUNCTION: 0x00A0FEF0
FxRefString::FxRefString(const char* str)
    : string(str, (unsigned int)-1)
{
}

// FUNCTION: 0x00A0FF50
FxRefString::~FxRefString()
{
}

// FUNCTION: 0x00A0FFC0
FxObject* FUN_00A0FFC0()
{
    return new FxRefString;
}

// FUNCTION: 0x00A100C0 OC3Ent::Face::FxRefString::`scalar deleting destructor'

}
}
