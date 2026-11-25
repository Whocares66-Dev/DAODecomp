#include "AnimModelLods.h"
#include "AnimBase.h"

// FUNCTION: 0x00A5D4A0
void AnimBase::SetModelVisibleFlag()
{
    Graphics::IBaseObject* m = modelLods->currentModel;
    if (m != 0) {
        m->SetFlagBits(0x20);
        modelLods->currentModel->SetTransformsDirty(true);
    }
}
