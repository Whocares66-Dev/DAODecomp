// Candidate for 0x006B7590 CCCreature::HandleMessage_PlaySoundSetEntryMessage.

#include "PlaySoundSetEntryMessage.h"  // verified class header (tools/adopt.py)


class CCCreature {
public:
    void PlaySoundSet(int soundSetId, float volume, int flags);
    bool HandleMessage_PlaySoundSetEntryMessage(PlaySoundSetEntryMessage* msg);
};

// FUNCTION: 0x006B7590
bool CCCreature::HandleMessage_PlaySoundSetEntryMessage(PlaySoundSetEntryMessage* msg)
{
    PlaySoundSet(msg->soundSetId, 1.0f, 0);
    return true;
}
