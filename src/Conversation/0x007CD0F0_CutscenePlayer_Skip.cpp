// Candidate for 0x007CD0F0 CutscenePlayer::Skip.

#include "CutscenePlayer.h"

// FUNCTION: 0x007CD0F0
void CutscenePlayer::Skip()
{
    float c = clock;
    flags &= 0xfd;
    state = 7;
    if (c >= runTime) {
        playedThrough = true;
    }
}
