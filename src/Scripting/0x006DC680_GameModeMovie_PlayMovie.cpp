#include "ECBase/ECString.h"
// Candidate for 0x006DC680 GameModeMovie::PlayMovie.



class GameModeController {
public:
    void SetGameMode(int mode, int a, int* b);
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class SoundManager {
public:
    static void* Get();
    void PlayOneShot(const ECBase::ECString& name, void* a, bool b, unsigned* c);
};

class GameModeMovie {
public:
    char pad0[0x84];
    bool playing;
    char pad1[0x14];
    bool disabled;
    void QueueMovie(ECBase::ECString* name);
    void PlayMovie(ECBase::ECString* name);
};

// FUNCTION: 0x006DC680
void GameModeMovie::PlayMovie(ECBase::ECString* name)
{
    if (!disabled) {
        if (name->size() > 0u) {
            QueueMovie(name);
        }
        g_clientExoApp->gameModeController->SetGameMode(10, 0, 0);
        {
            ((SoundManager*)SoundManager::Get())->PlayOneShot(L"audio_categories/ducking/OnMovie", 0, false, 0);
        }
        playing = true;
    }
}
