// VC8 intrin.h omits volatile on these two SDK intrinsic declarations.
#define _interlockedbittestandset vc8_interlockedbittestandset
#define _interlockedbittestandreset vc8_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

#include "GraphicsStructures/CSpeedTreeWind/WindInstance.h"
#include "Resources.h"

// The container header has a separate, incompatible view of WindInstance.
// Keep that view isolated; Smoother uses the complete WindInstance header above.
namespace WindContainerHeader {
#include "GraphicsStructures/CSpeedTreeWind.h"
}

// FUNCTION: 0x00A56140
void GraphicsStructures::CSpeedTreeWind::WindInstance::Smoother::Advance(float a, float b, float c)
{
    if (a > 1.0) a = 1.0;
    float fVar2 = a * b * (target - value);
    if (c != 0.0f) {
        if (fabsf(fVar2) > fabsf(unk8)) {
            if (a > 0.0f) {
                if (unkc > 0.0f) {
                    float d = fVar2 / a - unk8 / unkc;
                    if (d < -c) d = -c;
                    if (d > c) d = c;
                    fVar2 = d * a + unk8;
                }
            }
        }
        unk8 = fVar2;
        unkc = a;
    }
    value = fVar2 + value;
}

