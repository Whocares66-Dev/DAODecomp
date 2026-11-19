// Candidate for 0x005B70A0 MusicController::IsThemePlaying.

class MusicThemeWrapper {
public:
    bool IsPlaying(bool arg);
};

class MusicController {
public:
    int pad0[0x16];
    MusicThemeWrapper* theme;
    int pad1[(0x90 - 0x5C) / 4];
    bool initialised;
    bool IsThemePlaying();
};

// FUNCTION: 0x005B70A0
bool MusicController::IsThemePlaying()
{
    if (this->initialised && this->theme != 0) {
        return this->theme->IsPlaying(true);
    }
    return false;
}
