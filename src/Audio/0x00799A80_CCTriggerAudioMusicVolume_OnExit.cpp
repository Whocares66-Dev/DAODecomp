// Candidate for 0x00799A80 CCTriggerAudioMusicVolume::OnExit.

class CClientExoApp {
public:
    int GetGameMode();
};

extern CClientExoApp* g_clientExoApp;

class SoundManager {
public:
    static void* Get();
    bool SetMusicIntensity(float state, float delay);
};

class CCTrigger {
public:
    int pad[0x510 / 4];
};

class CCTriggerAudioMusicVolume : public CCTrigger {
public:
    void OnExit(bool controlled);
    int unk510;
    int unk514;
    float unk518;
    float unk51C;
    unsigned char unk520;
};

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
