#include "../../include/NxConvexForceFieldShapeDesc.h"

// From src/ThirdParty_PhysX/0x008A4B30_NxConvexForceFieldShapeDesc_isValid.cpp
// FUNCTION: 0x008A4B30
bool NxConvexForceFieldShapeDesc::isValid() const
{
    if (meshData) return true;
    return false;
}
NxConvexForceFieldShapeDesc* CreateNxConvexForceFieldShapeDesc() { return new NxConvexForceFieldShapeDesc; }

