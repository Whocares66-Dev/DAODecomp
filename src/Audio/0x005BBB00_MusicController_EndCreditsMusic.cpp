namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class MusicThemeWrapper {
public:
    bool SetTrack(void* track, bool flag, bool force);
};

class MusicController {
public:
    char pad0[0x54];
    int lastMode;
    MusicThemeWrapper* theme;
    char pad1[0x94 - 0x5c];
    unsigned char endOfGameCredits;

    bool SetTheme(void* name, bool oneShot);
    void EndCreditsMusic();
};

// FUNCTION: 0x005BBB00
void MusicController::EndCreditsMusic()
{
    if (endOfGameCredits != 0) {
        {
            std::wstring name(L"music/_menu");
            SetTheme(&name, false);
        }
        endOfGameCredits = 0;
    } else if (theme != 0) {
        std::wstring track(L"main");
        theme->SetTrack(&track, false, false);
    }
}
