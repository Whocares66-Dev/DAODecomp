#pragma once
#include "ECBase/ECString.h"

class MusicThemeWrapper;

// The game's music: the theme it plays, the track the theme is on and the ducking events that follow it. Size 0x98
// (operator new in SoundManager::Initialize 0x005BD660, constructor 0x005B6BE0); fields from the address library's
// structs.csv. The names are ECString: SetTheme 0x005BB510 assigns them with ECString::operator= 0x004C2AB0.
class MusicController {
public:
    MusicController();                                        // 0x005B6BE0
    ~MusicController();                                       // 0x005B7850
    bool Initialize(bool musicDisabled);                      // 0x005B6CB0
    bool SetIntensity(float state, float delay);              // 0x005B6CD0 (CCArea::SetSoundsAndMusicActive 0x0067C219: two floats pushed)
    void RestartTheme();                                      // 0x005B7070
    void StopTheme(int arg);                                  // 0x005B7080
    bool IsThemePlaying();                                    // 0x005B70A0
    bool PlayTrack(void* trackInfo);                          // 0x005B70C0
    bool SetTrack(void* track, bool flag, bool force);        // 0x005B7110
    void SetVolume(float volume);                             // 0x005B7130
    void ReturnToMainIfFlagged();                             // 0x005B73F0
    void ResetTheme();                                        // 0x005B7470
    // plays the named theme from now on (a one-shot theme is not returned to); false, and the theme stopped, when
    // music is off or the name is empty
    bool SetTheme(ECBase::ECString& name, bool oneShot);      // 0x005BB510
    void Update(float dt);                                    // 0x005BB630
    void StartCreditsMusic();                                 // 0x005BBA20
    void EndCreditsMusic();                                   // 0x005BBB00
    // starts or stops the explore and combat music ducking events as the theme's track and playing state change
    void UpdateDucks();                                       // 0x005BCCD0

    ECBase::ECString seenTrack;                               // +0x00
    ECBase::ECString themeName;                               // +0x1C
    ECBase::ECString returnTheme;                             // +0x38
    int lastMode;                                             // +0x54
    MusicThemeWrapper* theme;                                 // +0x58
    struct PendingTrack {
        ECBase::ECString name;
        bool returnToMain;
        float delay;

        PendingTrack() : delay(0.0f) { returnToMain = false; }
    } pendingTrack;                                          // +0x5C
    float volume;                                             // +0x80
    float optionsVolume;                                      // +0x84
    float pendingStateDelay;                                  // +0x88
    float pendingState;                                       // +0x8C
    unsigned char initialised;                                // +0x90
    unsigned char musicDisabled;                              // +0x91
    unsigned char oneShotTheme;                               // +0x92
    unsigned char themePlayingSeen;                           // +0x93
    unsigned char endOfGameCredits;                           // +0x94
    unsigned char creditsUseChargenTrack;                     // +0x95
    char pad96[2];
};
typedef char MusicController_size_check[sizeof(MusicController) == 0x98 ? 1 : -1];
