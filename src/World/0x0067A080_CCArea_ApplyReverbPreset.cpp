class SoundManager {
public:
    static SoundManager* Get();
    bool SetReverbPreset(void* nameWString, float unused, float time);
};

class CCArea {
public:
    int pad0[0x424 / 4];
    int reverbPreset[4];
    void ApplyReverbPreset(float fadeTime);
};

// FUNCTION: 0x0067A080
void CCArea::ApplyReverbPreset(float fadeTime)
{
    SoundManager::Get()->SetReverbPreset(reverbPreset, 0.0f, fadeTime);
}
