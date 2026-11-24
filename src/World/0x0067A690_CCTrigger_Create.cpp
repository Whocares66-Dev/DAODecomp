#include "CCTriggerAreaTransition.h"
#include "CCTriggerAudioMusicVolume.h"
#include "CCTriggerAudioVolume.h"
#include "CCTriggerTrap.h"
// Candidate for 0x0067A690 CCTrigger::Create.







// FUNCTION: 0x0067A690
void* CCTrigger::Create(int type)
{
    switch (type) {
    case 0:
        return new CCTrigger();
    case 2:
        return new CCTriggerTrap();
    case 1:
        return new CCTriggerAreaTransition();
    case 3:
        return new CCTriggerAudioReverb();
    case 4:
        return new CCTriggerAudioVolume();
    case 5:
        return new CCTriggerAudioMusicVolume();
    default:
        return new CCTrigger();
    }
}
