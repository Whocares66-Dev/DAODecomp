#include "AnimBaseWield.h"
#include "AnimModelLods.h"

// FUNCTION: 0x00A67010
void AnimBaseWield::SetTintColor(const Vector3* color, bool skipCompare)
{
    if (skipCompare || Vector3::NotEquals(color, &tintColor)) {
        AnimModelLods** p = weaponLods;
        int n = 2;
        do {
            if (*p != 0) {
                Graphics::IBaseObject* model = (*p)->currentModel;
                if (model != 0) {
                    model->SetTintColor((void*)color);
                }
            }
            ++p;
            --n;
        } while (n != 0);
    }
    AnimBase::SetTintColor(color, false);
}
