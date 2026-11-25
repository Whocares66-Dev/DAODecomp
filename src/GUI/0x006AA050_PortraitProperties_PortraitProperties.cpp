#include "PortraitProperties.h"

// PortraitProperties declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x006AA050 PortraitProperties::~PortraitProperties
void EmitPortraitPropertiesDestructor(PortraitProperties* object)
{
    object->PortraitProperties::~PortraitProperties();
}
