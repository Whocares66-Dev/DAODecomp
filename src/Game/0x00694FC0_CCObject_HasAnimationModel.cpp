// Candidate for 0x00694FC0 CCObject::HasAnimationModel.

class AnimBase {
public:
    bool HasSceneInstance();
};

#include "CCObject.h"

// FUNCTION: 0x00694FC0
unsigned char CCObject::HasAnimationModel()
{
    if (animBase != 0) {
        return animBase->HasSceneInstance();
    }
    return 0;
}
