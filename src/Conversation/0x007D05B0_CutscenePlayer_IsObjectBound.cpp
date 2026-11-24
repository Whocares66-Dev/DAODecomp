// best attempt, score 4 (0 = match), Claude Opus 5.5: NAME: bytes identical (score 4). 0x00C117B8 'CutscenePlayer::s_emptyBindRecord' is ECBase::ECDynArray<CutscenePlayer::BindRecord>::s_default (coordinator ruling: the checked vector's default is ECDynArray's). Body: count = bindRecords.size(); for i < count: if (((BindRecord*)bindRecords.GetOrDefault(i))->objectId == id) return true. Uses include/CutscenePlayer.h (new).
#include "CutscenePlayer.h"

// FUNCTION: 0x007D05B0
bool CutscenePlayer::IsObjectBound(unsigned int objectId)
{
    unsigned int count = bindRecords.size();
    for (unsigned int i = 0; i < count; ++i) {
        const BindRecord* record = (const BindRecord*)bindRecords.GetOrDefault(i);
        if (record->objectId == objectId)
            return true;
    }
    return false;
}
