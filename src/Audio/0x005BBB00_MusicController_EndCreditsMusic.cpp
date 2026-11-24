#include "ECBase/ECString.h"


class MusicThemeWrapper {
public:
    bool SetTrack( const ECBase::ECString& track, bool flag, bool force);
};

class MusicController {
public:
    char pad0[0x54];
    int lastMode;
    MusicThemeWrapper* theme;
    char pad1[0x94 - 0x5c];
    unsigned char endOfGameCredits;

    bool SetTheme( const ECBase::ECString& name, bool oneShot);
    void EndCreditsMusic();
};

// FUNCTION: 0x005BBB00
void MusicController::EndCreditsMusic()
{
    if (endOfGameCredits != 0) {
        {
            SetTheme(L"music/_menu", false);
        }
        endOfGameCredits = 0;
    } else if (theme != 0) {
        theme->SetTrack(L"main", false, false);
    }
}
