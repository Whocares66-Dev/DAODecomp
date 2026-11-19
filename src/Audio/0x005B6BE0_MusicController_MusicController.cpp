// Candidate for 0x005B6BE0 MusicController::MusicController.

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class MusicThemeWrapper;

struct PendingTrack {
    std::wstring name;
    unsigned char returnToMain;
    float delay;
    PendingTrack() { delay = 0.0f; returnToMain = 0; }
    ~PendingTrack();
};

class MusicController {
public:
    std::wstring seenTrack;
    std::wstring themeName;
    std::wstring returnTheme;
    int lastMode;
    MusicThemeWrapper* theme;
    PendingTrack pendingTrack;
    float volume;
    float optionsVolume;
    float pendingStateDelay;
    float pendingState;
    unsigned char initialised;
    unsigned char musicDisabled;
    unsigned char oneShotTheme;
    unsigned char themePlayingSeen;
    unsigned char endOfGameCredits;
    unsigned char creditsUseChargenTrack;

    MusicController();
    void ResetTheme();
    ~MusicController();
};

// FUNCTION: 0x005B6BE0
MusicController::MusicController()
{
    lastMode = -1;
    volume = 1.0f;
    initialised = 0;
    optionsVolume = 1.0f;
    musicDisabled = 0;
    theme = 0;
    pendingStateDelay = -1.0f;
    oneShotTheme = 0;
    themePlayingSeen = 0;
    pendingState = 0.0f;
    endOfGameCredits = 0;
    creditsUseChargenTrack = 1;
    pendingTrack.delay = -1.0f;
}
