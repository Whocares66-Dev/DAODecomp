#include "ECBase/ECString.h"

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

// The callees take the name's address: a literal passed straight to a const ECString& helper (AGENTS.md).
static __forceinline bool SetThemeNamed(MusicController* c, const ECBase::ECString& name) { return c->SetTheme((void*)&name, false); }
static __forceinline bool SetTrackNamed(MusicController* c, const ECBase::ECString& name) { return c->theme->SetTrack((void*)&name, false, false); }

// FUNCTION: 0x005BBA20
void MusicController::StartCreditsMusic()
{
    if (endOfGameCredits != 0) {
        SetThemeNamed(this, L"music/_EndOfGameCredits");
    }
    else {
        if (theme == 0) return;
        if (creditsUseChargenTrack != 0) {
            SetTrackNamed(this, L"chargen");
        }
        else {
            SetTrackNamed(this, L"credits_df");
        }
    }
}
