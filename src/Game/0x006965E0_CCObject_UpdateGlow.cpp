#include "CCObject.h"
#include "CCPlaceable.h"

extern unsigned char g_objectGlowEnabled;

// FUNCTION: 0x006965E0
void CCObject::UpdateGlow()
{
    if (CanGlow()) {
        if (IsRoomInView()) {
            CCPlaceable* placeable = AsPlaceable();
            if (placeable != 0 && placeable->trapDetected != 0) {
                placeable->SetGlow(2);
                return;
            }
            if (g_objectGlowEnabled != 0) {
                SetGlow(1);
                return;
            }
            if (unk42F != 0 || unk430 != 0) {
                SetGlow(1);
                return;
            }
            if (unk42E != 0) {
                SetGlow(1);
                return;
            }
            SetGlow(0);
            return;
        }
    }
    SetGlow(0);
}
