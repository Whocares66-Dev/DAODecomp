#include "SoundManager.h"
#include "CCTriggerAudioMusicVolume.h"
// Candidate for 0x00799A80 CCTriggerAudioMusicVolume::OnExit.

class CClientExoApp {
public:
    int GetGameMode();
};

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00799A80
void CCTriggerAudioMusicVolume::OnExit(bool controlled)
{
    if (controlled) {
        if (g_clientExoApp->GetGameMode() != 9) {
            float state = (float)unk514;
            ((SoundManager*)SoundManager::Get())->SetMusicIntensity(state, unk51C);
            unk520 = 0;
        }
    }
}
