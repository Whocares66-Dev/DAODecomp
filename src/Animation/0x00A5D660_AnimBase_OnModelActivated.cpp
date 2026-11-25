#include "AnimModelLods.h"

// FUNCTION: 0x00A5D660
void AnimBase::OnModelActivated(int state)
{
    if (state == 0) {
        AddModelToScene(modelLods->currentModel);
        ResetGore();
    }
    void (__cdecl* cb)(unsigned int, int) = modelActivatedCallback;
    currentLodLevel = ownerLodLevel;
    if (cb != 0) {
        cb(modelActivatedCallbackArg, state);
    }
    if (state == 1) {
        Math::VectorUA4f previous(&color);
        color.Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(0.0f, 0.0f, 0.0f, -1.0f));
        SetColor(&previous);
        SetTintColor(&tintColor, true);
    }
}
