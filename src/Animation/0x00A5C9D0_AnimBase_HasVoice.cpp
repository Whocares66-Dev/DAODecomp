// Candidate for 0x00A5C9D0 AnimBase::HasVoice. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class SoundEventInstance;

#include "AnimBase.h"


// FUNCTION: 0x00A5C9D0
bool AnimBase::HasVoice()
{
    return voiceEvent != 0;
}
