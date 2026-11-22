#include "GraphicsStructures/CSpeedTreeWind/WindInstance.h"
// VC8's SDK declares volatile variants that conflict with intrin.h.
#define _interlockedbittestandset _sdk_interlockedbittestandset
#define _interlockedbittestandreset _sdk_interlockedbittestandreset
#include "Resources.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Gff4/TemplateView.h"

// The container header publishes a separate, incompatible view of the owner.
// Keep that view isolated while using the instance header's Oscillation layout.
namespace WindContainerHeader {
namespace Gff4 { using ::Gff4::TemplateView; }
#include "GraphicsStructures/CSpeedTreeWind.h"
}

// FUNCTION: 0x00A562B0
void GraphicsStructures::CSpeedTreeWind::WindInstance::Oscillation::Fill(void* params, float dt, float t)
{
    float* p = (float*)params;
    float amp = p[0] + t * (p[1] - p[0]);
    float x = p[2] + t * (p[3] - p[2]);
    unk0 = x * dt + unk0;
    unsigned n = values.count;
    float fn = (float)n;
    float freq = (float)(6.283180236816406 / fn);
    for (unsigned i = 0; i < n; ++i) {
        float arg = (float)i * freq + unk0;
        float s = sin(arg);
        float* out = (i >= values.count) ? &ECBase::ECStaticArray<float>::s_default : values.data + i;
        *out = s * amp;
    }
}
