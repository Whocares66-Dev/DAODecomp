// Candidate for 0x005B7130 MusicController::SetVolume.

#include "MusicThemeWrapper.h"
#include "MusicController.h"


// FUNCTION: 0x005B7130
void MusicController::SetVolume(float volume)
{
    this->volume = volume;
    if (this->theme != 0) {
        this->theme->SetVolume(volume * this->optionsVolume);
    }
}
