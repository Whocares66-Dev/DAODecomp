#include "CCSoundObject.h"
#include "CCTriggerAudioVolume.h"
#include "CClientExoApp.h"
// Candidate for 0x0079B7D0 CCTriggerAudioVolume::SetLocation.



extern unsigned int DAT_00C34AA0[];


// FUNCTION: 0x0079B7D0
void CCTriggerAudioVolume::SetLocation(CCArea* area, void* position, int flag)
{
    CCTrigger::SetLocation(area, position, flag);
    unsigned int count = sounds.Size();
    unsigned int i = 0;
    if (count > 0) {
        do {
            unsigned int* p;
            if (i >= sounds.Size())
                p = &DAT_00C34AA0[0];
            else
                p = &sounds.Data()[i];
            CCSoundObject* so = g_clientExoApp->GetSoundObjectById(*p);
            so->AddToArea(area);
            ++i;
        } while (i < count);
    }
}
