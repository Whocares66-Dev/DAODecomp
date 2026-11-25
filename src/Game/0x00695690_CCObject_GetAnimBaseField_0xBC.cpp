// Candidate for 0x00695690 CCObject::GetAnimBaseField_0xBC.

class AnimBase {
public:
    int pad0[0x2F];
    int rootMotionClipTimeMs;
};

#include "CCObject.h"

// FUNCTION: 0x00695690
int CCObject::GetAnimBaseField_0xBC()
{
    if (animBase != 0) {
        return animBase->rootMotionClipTimeMs;
    }
    return 0;
}
