#include "GraphicsStructures/PHYToBlueprintBuilder.h"

namespace Physics {
void __fastcall CopyJointSpringDesc(void*, void*, float* d, float* s);
}

// FUNCTION: 0x005B0010
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalTwistSpring(float* desc)
{
    if (data28) {
        Physics::CopyJointSpringDesc(this, desc, (float*)((char*)data28 + 0xd8), desc);
    }
}
