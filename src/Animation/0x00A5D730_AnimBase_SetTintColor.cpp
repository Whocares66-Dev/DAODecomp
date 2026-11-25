#include "Math/Vector3.h"
#include "AnimModelLods.h"
#include "AnimBase.h"

class AnimModel {
public:
    int pad0[1];
};



// FUNCTION: 0x00A5D730
void AnimBase::SetTintColor(const Vector3* color, bool skipCompare)
{
    if (!skipCompare && !Vector3::NotEquals(color, (const Vector3 *)(&pad_1C[0]))) {
        return;
    }
    volatile float* dst = (volatile float*)&pad_1C[0];
    dst[0] = color->x;
    dst[1] = color->y;
    dst[2] = color->z;
    AnimModel* model = (AnimModel *)(modelLods->currentModel);
    if (model != 0) {
        typedef void (__thiscall *SlotFn)(AnimModel*, const Vector3*);
        void** vt = *(void***)model;
        ((SlotFn)vt[0x10c / 4])(model, color);
    }
}
