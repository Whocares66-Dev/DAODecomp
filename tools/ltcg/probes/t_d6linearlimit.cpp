// best attempt, score 2 (0 = match), Claude Opus 5.5: LTCG: score 2, only the scratch register differs: the original loads the argument into edx and leaves ecx (this) untouched before calling the __stdcall Physics::Copy* helper; a per-file compile uses ecx. The sibling setters in src/Physics/PHYToBlueprintBuilder.cpp match only via a fake __fastcall(void*,void*,d,s) helper signature (a stand-in). Whole-program build. Signature (float* desc) read and put in PHYToBlueprintBuilder.h.
#include "GraphicsStructures/PHYToBlueprintBuilder.h"

namespace Physics {
void __stdcall CopyJointLimitSoftDesc(float* dest, float* src);
}

// FUNCTION: 0x005AFE90
void GraphicsStructures::PHYToBlueprintBuilder::SetD6LinearLimit(float* desc)
{
    if (data28 != 0) {
        Physics::CopyJointLimitSoftDesc((float*)((char*)data28 + 0xb8), desc);
    }
}
