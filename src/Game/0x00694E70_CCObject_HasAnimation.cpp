// Candidate for 0x00694E70 CCObject::HasAnimation.

class AnimBase {
public:
    void* GetNodeById(int id);
};

#include "CCObject.h"

// FUNCTION: 0x00694E70
bool CCObject::HasAnimation(int id)
{
    bool result = false;
    if (animBase != 0) {
        result = animBase->GetNodeById(id) != 0;
    }
    return result;
}
