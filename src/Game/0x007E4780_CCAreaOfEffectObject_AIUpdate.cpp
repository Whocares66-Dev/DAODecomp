#include "CCAreaOfEffectObject.h"

// FUNCTION: 0x007E4780
void CCAreaOfEffectObject::AIUpdate(float arg)
{
    unsigned char index = 0;
    if (0 < this->stateCount) {
        unsigned int i = 0;
        do {
            if (this->stateFlags[i] > 0) {
                this->stateFlags[i] = 0;
                if (this->stateAnimIds[i] == 1) {
                    this->SetStateAnimation(2, index);
                }
            }
            index = index + 1;
            i = index;
        } while ((int)i < this->stateCount);
    }
    if (this->stateAnimator != 0 && this->stateAnimatorReady == 0) {
        this->stateAnimatorReady = 1;
    }
}
