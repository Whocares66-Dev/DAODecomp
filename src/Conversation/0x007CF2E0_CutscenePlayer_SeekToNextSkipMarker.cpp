#include "SoundManager.h"
#include "CutscenePlayer.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
class MusicController {
public:
    void ReturnToMainIfFlagged();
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
