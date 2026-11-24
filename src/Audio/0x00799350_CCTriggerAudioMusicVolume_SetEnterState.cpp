#include "CCTriggerAudioMusicVolume.h"
// Candidate for 0x00799350 CCTriggerAudioMusicVolume::SetEnterState.



// FUNCTION: 0x00799350
void CCTriggerAudioMusicVolume::SetEnterState(int enterState)
{
    unk510 = enterState;
    if (unk520) {
        OnEnter(true);
    }
}
