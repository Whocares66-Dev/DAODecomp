#include "GraphicsStructures/PHYToBlueprintBuilder.h"

namespace Physics {
void __fastcall CopyJointLimitSoftDesc(void*, void*, float* d, float* s);
}

// FUNCTION: 0x005AFE90
void GraphicsStructures::PHYToBlueprintBuilder::SetD6LinearLimit(float* desc)
{
    if (data28) {
        Physics::CopyJointLimitSoftDesc(this, desc, (float*)((char*)data28 + 0xb8), desc);
    }
}
