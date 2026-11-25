// Candidate for 0x0069F360 CCCreature::SetDecayDelay.

extern int g_timeBeforeDecay;

#include "CCCreature.h"


// FUNCTION: 0x0069F360
void CCCreature::SetDecayDelay(int delay)
{
    int now = g_timeBeforeDecay;
    int fade = s_corpseFadeMs;
    int elapsed = now - decayTime;
    decayDelaySet = true;
    if (elapsed >= fade)
    {
        decayTime = now - fade - delay - 1;
    }
}
