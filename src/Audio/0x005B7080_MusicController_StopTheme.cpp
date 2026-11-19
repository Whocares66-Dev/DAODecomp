// Candidate for 0x005B7080 MusicController::StopTheme.

class MusicThemeWrapper {
public:
    void Stop(int arg);
};

class MusicController {
public:
    int pad0[0x16];
    MusicThemeWrapper* theme;
    int pad1[(0x90 - 0x5C) / 4];
    bool initialised;
    void StopTheme(int arg);
};

// FUNCTION: 0x005B7080
void MusicController::StopTheme(int arg)
{
    if (this->initialised && this->theme) {
        this->theme->Stop(arg);
    }
}
