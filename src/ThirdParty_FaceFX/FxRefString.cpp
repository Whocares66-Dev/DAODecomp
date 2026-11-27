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

// The compiler's scalar deleting destructor, emitted with the vftable in this file.
// FUNCTION: 0x00A100C0 OC3Ent::Face::FxRefString::`scalar deleting destructor'

}
}
