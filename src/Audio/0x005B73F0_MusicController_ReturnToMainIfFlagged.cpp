#include "ECBase/ECString.h"
// Candidate for 0x005B73F0 MusicController::ReturnToMainIfFlagged. Check: python tools/daocheck.py <this file>



class MusicThemeWrapper {
public:
    bool GetReturnToMainOnEnd();
};

class MusicController {
public:
    int pad0[0x16];
    MusicThemeWrapper* theme;
    ECBase::ECString returnTheme;
    bool SetTrack( const ECBase::ECString& track, bool flag, bool force);
    void ReturnToMainIfFlagged();
};

// FUNCTION: 0x005B73F0
void MusicController::ReturnToMainIfFlagged()
{
    if (this->theme != 0)
    {
        if (this->theme->GetReturnToMainOnEnd())
        {
            this->SetTrack(L"main", false, true);
        }
    }
}
