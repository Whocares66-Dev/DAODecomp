#include "SoundManager.h"
#include "CCTriggerAudioMusicVolume.h"
// Candidate for 0x00799380 CCTriggerAudioMusicVolume::OnEnter.



// FUNCTION: 0x00799380
void CCTriggerAudioMusicVolume::OnEnter(bool controlled)
{
    if (controlled) {
        float state = (float)unk510;
        ((SoundManager*)SoundManager::Get())->SetMusicIntensity(state, unk518);
        unk520 = 1;
    }
}
