#include "Math/Vector3.h"
#include "AnimModelLods.h"
#include "AnimBase.h"
#include "AnimBaseWield.h"

class AnimModel {
public:
    int pad0[1];
};




// FUNCTION: 0x00A67010
void AnimBaseWield::SetTintColor(const Vector3* color, bool skipCompare)
{
    if (skipCompare || Vector3::NotEquals(color, (const Vector3 *)(&pad_1C[0]))) {
        AnimModelLods** p = weaponLods;
        int n = 2;
        do {
            if (*p != 0 && (*p)->currentModel != 0) {
                AnimModel* model = (AnimModel *)((*p)->currentModel);
                typedef void (__thiscall *SlotFn)(AnimModel*, const Vector3*);
                void** vt = *(void***)model;
                ((SlotFn)vt[0x10c / 4])(model, color);
            }
            ++p;
            --n;
        } while (n != 0);
    }
    AnimBase::SetTintColor(color, false);
}
