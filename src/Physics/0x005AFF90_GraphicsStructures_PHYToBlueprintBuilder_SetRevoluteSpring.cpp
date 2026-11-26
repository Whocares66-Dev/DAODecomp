#include "GraphicsStructures/PHYToBlueprintBuilder.h"

namespace Physics {
void __fastcall CopyJointSpringDesc(void*, void*, float* d, float* s);
}

// FUNCTION: 0x005AFF90
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteSpring(float* desc)
{
    if (data28) {
        Physics::CopyJointSpringDesc(this, desc, (float*)((char*)data28 + 0xc4), desc);
    }
}
