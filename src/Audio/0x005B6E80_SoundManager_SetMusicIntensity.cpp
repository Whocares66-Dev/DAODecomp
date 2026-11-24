#include "SoundManager.h"
// Candidate for 0x005B6E80 SoundManager::SetMusicIntensity.

class MusicController {
public:
    bool SetIntensity(float state, float delay);
};

// FUNCTION: 0x005B6E80
bool SoundManager::SetMusicIntensity(float state, float delay)
{
    if (music != 0) {
        return music->SetIntensity(state, delay);
    }
    return false;
}
