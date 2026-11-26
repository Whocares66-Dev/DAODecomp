#include "GraphicsStructures/PHYToBlueprintBuilder.h"

namespace Physics {
void __fastcall CopyJointSpringDesc(void*, void*, float* d, float* s);
}

// FUNCTION: 0x005AFF30
void GraphicsStructures::PHYToBlueprintBuilder::SetDistanceSpring(float* desc)
{
    if (data28) {
        Physics::CopyJointSpringDesc(this, desc, (float*)((char*)data28 + 0xa8), desc);
    }
}
