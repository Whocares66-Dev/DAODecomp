#include "SoundManager.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
class MusicController {
public:
    void ReturnToMainIfFlagged();
};



class CutscenePlayer {
public:
    char pad0[0x10];
    float accumulator;
    char pad1[0x190 - 0x14];
    ECBase::ECDynArray<float> skipMarkers;
    char pad2[0x1b0 - 0x1a0];
    float jumpTarget;

    bool SeekToNextSkipMarker();
};

// FUNCTION: 0x007CF2E0
bool CutscenePlayer::SeekToNextSkipMarker()
{
    for (unsigned i = 0; i < skipMarkers.size(); ++i) {
        if (skipMarkers[i] > accumulator) {
            jumpTarget = skipMarkers[i];
            return true;
        }
    }
    if (((SoundManager*)SoundManager::Get())->music)
        ((SoundManager*)SoundManager::Get())->music->ReturnToMainIfFlagged();
    return false;
}
