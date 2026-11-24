#include "EC/Cutscene/Actor/Action.h"

namespace EC { namespace Cutscene {
class LookAt {
public:
    void StartPartClips();
    void ResetToNeutralNoRestart();
};

class Actor::ClipRecord {
public:
    std::wstring name, desc;
    float f38, f3C;
    int unk40;
};

class Actor::BlendGadRecord {};
typedef ECBase::ECDynArray<Actor::ClipRecord> ClipArray;

}
}

// FUNCTION: 0x007D8920
void EC::Cutscene::Actor::Reset()
{
    field_0x164 = 0.0f;
    for (unsigned i = 0; i < clipRecords.size(); ++i) {
        RemoveAnimation(&clipRecords[i].name, &clipRecords[i].desc);
    }
    clipRecords.Clear(false);
    if (usesPose) {
        RemoveAnimation(&treeName, &poseClip);
        RemoveAnimation(&treeName, &transitionClip);
        RemoveAnimation(&treeName, &previousPoseClip);
        previousPosePlaying = false;
        transitionPlaying = false;
        posePlaying = false;
    }
    blendList.Clear(false);
    extendedList.Clear(false);
    for (unsigned k = 0; k < actions.size(); ++k) {
        actions[k]->Reset();
        actions[k]->firstFrame = true;
    }
    LookAt* lk = GetLookAt();
    void* p = FindConversationParticipant();
    if (p == 0 && lk != 0) {
        lk->ResetToNeutralNoRestart();
        lk->StartPartClips();
    }
    ResetModelAnimation();
}
