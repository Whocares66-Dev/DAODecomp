// Candidate for 0x00A5C9E0 AnimBase::IsVoicePlaying. Check: python tools/daocheck.py <this file>

#include "SoundEventInstance.h"

#include "AnimBase.h"


// FUNCTION: 0x00A5C9E0
bool AnimBase::IsVoicePlaying()
{
    if (voiceEvent != 0) {
        if (voiceEvent->IsPlaying(1)) {
            return true;
        }
    }
    return false;
}
