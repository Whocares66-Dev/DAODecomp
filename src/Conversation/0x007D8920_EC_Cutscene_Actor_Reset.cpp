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
    static ClipRecord s_empty;
};

class Actor::BlendGadRecord {};
typedef ECBase::ECDynArray<Actor::ClipRecord> ClipArray;

static __forceinline unsigned ClipCount(const ClipArray& clips) {
    Actor::ClipRecord* first = const_cast<Actor::ClipRecord* volatile&>(clips._Myfirst);
    return first == 0 ? 0 : (reinterpret_cast<char*>(clips._Mylast) - reinterpret_cast<char*>(first)) / (int)sizeof(Actor::ClipRecord);
}

static __forceinline Actor::ClipRecord& ClipAt(ClipArray& clips, unsigned i) {
    if (i < ClipCount(clips))
        return static_cast<Actor::ClipRecord* volatile&>(clips._Myfirst)[i];
    return Actor::ClipRecord::s_empty;
}

}
}

// FUNCTION: 0x007D8920
void EC::Cutscene::Actor::Reset()
{
    field_0x164 = 0.0f;
    unsigned i = 0;
    ClipArray& records = clipRecords;
    for (; i < ClipCount(records); ++i) {
        RemoveAnimation(&ClipAt(records, i).name, &ClipAt(records, i).desc);
    }
    clipRecords._Tidy('\0');
    if (usesPose) {
        RemoveAnimation(&treeName, &poseClip);
        RemoveAnimation(&treeName, &transitionClip);
        RemoveAnimation(&treeName, &previousPoseClip);
        previousPosePlaying = false;
        transitionPlaying = false;
        posePlaying = false;
    }
    blendList._Tidy('\0');
    extendedList._Tidy('\0');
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
