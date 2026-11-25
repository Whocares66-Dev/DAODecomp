class AnimBase {
public:
    int GetNodeLengthById(int id);
};

#include "CCObject.h"

// FUNCTION: 0x00694E50
int CCObject::AnimationLength(int id)
{
    if (animBase != 0) {
        return animBase->GetNodeLengthById(id);
    }
    return 0;
}
