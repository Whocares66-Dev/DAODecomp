// Candidate for 0x005B7130 MusicController::SetVolume.

class MusicThemeWrapper {
public:
    void SetVolume(float volume);
};

class MusicController {
public:
    int pad0[0x16];
    MusicThemeWrapper* theme;
    int pad1[(0x80 - 0x5C) / 4];
    float volume;
    float optionsVolume;
    void SetVolume(float volume);
};

// FUNCTION: 0x005B7130
void MusicController::SetVolume(float volume)
{
    this->volume = volume;
    if (this->theme != 0) {
        this->theme->SetVolume(volume * this->optionsVolume);
    }
}
