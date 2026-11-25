#include "ECBase/ECString.h"

extern ECBase::ECString g_emptyString;

class GdaTables {
public:
    static void* GetAnimNameOrEmpty(unsigned int animId);
};

#include "AnimBase.h"


// FUNCTION: 0x00A5FCC0
void AnimBase::SetCurrentAnimation(int animId, float speed, float blend, float startOffset, void* name, void* treeName, bool startRootMotion)
{
    if (IsAnimationLooping(animId)) {
        nextAnimId = animId;
    }
    previousAnimId = currentAnimId;
    previousRootTree = currentRootTree;
    currentAnimId = animId;
    currentAnimName = g_emptyString;
    if (((ECBase::ECString*)name)->size() == 0 && currentAnimId != 0) {
        currentAnimName = *(ECBase::ECString*)GdaTables::GetAnimNameOrEmpty(currentAnimId);
    } else {
        currentAnimName = *(ECBase::ECString*)name;
    }
    if (((ECBase::ECString*)treeName)->size() == 0) {
        currentRootTree = g_emptyString;
        void* found = FindTreeNameForClip(&currentAnimName);
        if (found != 0) {
            currentRootTree = *(ECBase::ECString*)found;
        }
    } else {
        currentRootTree = *(ECBase::ECString*)treeName;
    }
    this->speed = speed;
    this->blend = blend;
    SetNextAnimationIfNotLooping(animId);
    PlayCurrentAnimation(startOffset, startRootMotion);
}
