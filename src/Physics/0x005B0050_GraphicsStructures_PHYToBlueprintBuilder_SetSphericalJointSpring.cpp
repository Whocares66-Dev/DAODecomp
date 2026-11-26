#include "GraphicsStructures/PHYToBlueprintBuilder.h"

namespace Physics {
void __fastcall CopyJointSpringDesc(void*, void*, float* d, float* s);
}

// FUNCTION: 0x005B0050
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalJointSpring(float* desc)
{
    if (data28) {
        Physics::CopyJointSpringDesc(this, desc, (float*)((char*)data28 + 0xf0), desc);
    }
}
