// Candidate for 0x005B7080 MusicController::StopTheme.

#include "MusicThemeWrapper.h"
#include "MusicController.h"


// FUNCTION: 0x005B7080
void MusicController::StopTheme(int arg)
{
    if (this->initialised && this->theme) {
        this->theme->Stop(arg);
    }
}
