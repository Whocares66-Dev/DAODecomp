#include "AnimModelLods.h"

// FUNCTION: 0x00A5D730
void AnimBase::SetTintColor(const Vector3* color, bool skipCompare)
{
    if (!skipCompare && !Vector3::NotEquals(color, &tintColor)) {
        return;
    }
    volatile float* dst = &tintColor.x;
    dst[0] = color->x;
    dst[1] = color->y;
    dst[2] = color->z;
    Graphics::IBaseObject* model = modelLods->currentModel;
    if (model != 0) {
        model->SetTintColor((void*)color);
    }
}
