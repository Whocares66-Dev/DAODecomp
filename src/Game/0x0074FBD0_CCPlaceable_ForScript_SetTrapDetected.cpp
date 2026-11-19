class CCObject {
public:
    static void UpdateGlow();
};

#include <CCPlaceable.h>

// FUNCTION: 0x0074FBD0
void CCPlaceable::ForScript_SetTrapDetected(int value, bool flag)
{
    if (flag || trapDetected != value) {
        trapDetected = value;
        CCObject::UpdateGlow();
        if (value != 0) {
            StampTrapPatch();
            return;
        }
        UnstampTrapPatch();
    }
}
