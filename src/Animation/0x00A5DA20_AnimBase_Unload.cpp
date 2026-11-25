#include "ECBase/ECString.h"


class AnimModelLods {
public:
    void Reset();
};

#include "AnimBase.h"


extern ECBase::ECString g_emptyString;

// FUNCTION: 0x00A5DA20
void AnimBase::Unload()
{
    RemoveAllTrees();
    StopVoice(true, false);
    modelLods->Reset();
    sceneInstance = 0;
    currentRootTree = g_emptyString;
}
