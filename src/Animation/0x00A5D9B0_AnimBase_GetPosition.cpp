#include "AnimModelLods.h"
#include "AnimBase.h"
#include "Math/Vector4f.h"

// FUNCTION: 0x00A5D9B0
void* AnimBase::GetPosition(void* outPosition)
{
    Math::Vector4f* __restrict out = (Math::Vector4f*)outPosition;
    AnimModelLods* lods = modelLods;
    float zero = 0.0f;
    out->x = zero;
    out->y = zero;
    out->z = zero;
    if (lods->currentModel) {
        Math::Vector4f v;
        const Math::Vector4f* p = &static_cast<const Math::Vector4f&>(lods->currentModel->GetPlace());
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
        v.w = p->w;
        v.NormalizeW();
        out->v = v.v;
    }
    return out;
}
