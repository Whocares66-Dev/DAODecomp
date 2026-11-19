class MusicThemeWrapper {
public:
    void Restart();
};

class MusicController {
public:
    int pad0[0x16];
    MusicThemeWrapper* theme;
    void RestartTheme();
};

// FUNCTION: 0x005B7070
void MusicController::RestartTheme()
{
    if (this->theme != 0)
    {
        this->theme->Restart();
    }
}
