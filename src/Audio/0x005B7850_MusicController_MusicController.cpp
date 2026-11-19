// best attempt, score 4 (0 = match), Claude Haiku 5.5: score 4: 0 bytes differ (all 124 bytes match), only 1 reference problem: aux __ehhandler$??1MusicController+0x25 shows one symbol at two addresses (original 0x004C0DB0 and 0x00413E40); mine calls 0x413E40 from the EH unwind funclet where the original has 0x4C0DB0 in the body. Candidate: stand-in std::wstring {int pad[7]; ~wstring();} with members seenTrack(0),themeName(0x1C),returnTheme(0x38),lastMode,theme,pendingTrack(0x5C); body is just ResetTheme(). Suspect the EH funclet's wstring destructor resolves to a different folded symbol (0x413E40) than the body's call; not fixed. Tried `~wstring() throw()`: removes EH frame, worse (45 bytes differ). NAME: 0x00413E40 possibly a second std::wstring-ish destructor; check the address library for what 0x413E40 is.
// Candidate for 0x005B7850 MusicController::~MusicController.

namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}

class MusicThemeWrapper;

class MusicController {
public:
    std::wstring seenTrack;
    std::wstring themeName;
    std::wstring returnTheme;
    int lastMode;
    MusicThemeWrapper* theme;
    std::wstring pendingTrack;
    unsigned char pendingReturnToMain;
    float pendingTrackDelay;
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

    void ResetTheme();
    ~MusicController();
};

// FUNCTION: 0x005B7850
MusicController::~MusicController()
{
    ResetTheme();
}
