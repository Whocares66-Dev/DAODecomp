// Candidate for 0x006DC680 GameModeMovie::PlayMovie.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad0[5];
    unsigned unk14;
    int pad1;
};
}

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
    void PlayOneShot(std::wstring* name, void* a, bool b, unsigned* c);
};

class GameModeMovie {
public:
    char pad0[0x84];
    bool playing;
    char pad1[0x14];
    bool disabled;
    void QueueMovie(std::wstring* name);
    void PlayMovie(std::wstring* name);
};

// FUNCTION: 0x006DC680
void GameModeMovie::PlayMovie(std::wstring* name)
{
    if (!disabled) {
        if (name->unk14 > 0u) {
            QueueMovie(name);
        }
        g_clientExoApp->gameModeController->SetGameMode(10, 0, 0);
        {
            std::wstring s(L"audio_categories/ducking/OnMovie");
            ((SoundManager*)SoundManager::Get())->PlayOneShot(&s, 0, false, 0);
        }
        playing = true;
    }
}
