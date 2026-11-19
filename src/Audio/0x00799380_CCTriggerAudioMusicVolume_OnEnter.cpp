// Candidate for 0x00799380 CCTriggerAudioMusicVolume::OnEnter.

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
    void OnEnter(bool controlled);
    int unk510;
    int unk514;
    float unk518;
    float unk51C;
    unsigned char unk520;
};

// FUNCTION: 0x00799380
void CCTriggerAudioMusicVolume::OnEnter(bool controlled)
{
    if (controlled) {
        float state = (float)unk510;
        ((SoundManager*)SoundManager::Get())->SetMusicIntensity(state, unk518);
        unk520 = 1;
    }
}
