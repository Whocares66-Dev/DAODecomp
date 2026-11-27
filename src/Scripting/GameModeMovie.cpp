#include "GameModeMovie.h"
#include "CClientExoApp.h"
#include "GameModeController.h"
#include "SoundManager.h"

static __forceinline void PlayMovieDuckCue(const ECBase::ECString& cue)
{
    SoundManager::Get()->PlayOneShot(const_cast<ECBase::ECString*>(&cue), 0, false, 0);
}

// FUNCTION: 0x006DC680
void GameModeMovie::PlayMovie(ECBase::ECString* name)
{
    if (!disabled) {
        if (name->size() > 0u) {
            QueueMovie(name);
        }
        g_clientExoApp->gameModeController->SetGameMode(10, 0, 0);
        PlayMovieDuckCue(L"audio_categories/ducking/OnMovie");
        playing = true;
    }
}
