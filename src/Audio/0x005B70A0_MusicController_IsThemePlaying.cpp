// Candidate for 0x005B70A0 MusicController::IsThemePlaying.

#include "MusicThemeWrapper.h"
#include "MusicController.h"


// FUNCTION: 0x005B70A0
bool MusicController::IsThemePlaying()
{
    if (this->initialised && this->theme != 0) {
        return this->theme->IsPlaying(true);
    }
    return false;
}
