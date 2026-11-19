namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class MusicThemeWrapper;

class MusicController {
public:
    char pad0[0x54];
    int lastMode;
    MusicThemeWrapper* theme;
    char pad1[0x94 - 0x5c];
    unsigned char endOfGameCredits;
    unsigned char creditsUseChargenTrack;

    bool SetTheme(void* name, bool oneShot);
    void StartCreditsMusic();
};

class MusicThemeWrapper {
public:
    bool SetTrack(void* track, bool flag, bool force);
};

// FUNCTION: 0x005BBA20
void MusicController::StartCreditsMusic()
{
    if (endOfGameCredits != 0) {
        std::wstring track(L"music/_EndOfGameCredits");
        SetTheme(&track, false);
    }
    else {
        if (theme == 0) return;
        if (creditsUseChargenTrack != 0) {
            std::wstring track(L"chargen");
            theme->SetTrack(&track, false, false);
        }
        else {
            std::wstring track(L"credits_df");
            theme->SetTrack(&track, false, false);
        }
    }
}
