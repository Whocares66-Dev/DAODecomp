#include "AnimModelLods.h"
#include "AnimBase.h"
#include "Quaternion.h"

// FUNCTION: 0x00A5CD00
void* AnimBase::GetOrientation(void* outQuat)
{
    Quaternion* out = (Quaternion*)outQuat;
    AnimModelLods* lods = modelLods;
    void* model = lods->currentModel;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    out->w = 1.0f;
    if (model) {
        *out = lods->currentModel->GetOrientation();

    }
    return outQuat;
}
