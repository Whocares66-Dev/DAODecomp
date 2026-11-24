#include "CCSoundObject.h"
#include "CCTriggerAudioVolume.h"
#include "CClientExoApp.h"
// Candidate for 0x0079AD70 CCTriggerAudioVolume::RemoveFromArea.

extern unsigned int DAT_00c34aa0;


// FUNCTION: 0x0079AD70
void CCTriggerAudioVolume::RemoveFromArea()
{
    CCTrigger::RemoveFromArea();
    unsigned int n = sounds.Size();
    for (unsigned int i = 0; i < n; ++i) {
        unsigned int* p;
        if (i >= sounds.Size()) {
            p = &DAT_00c34aa0;
        } else {
            p = &sounds.Data()[i];
        }
        CCSoundObject* obj = g_clientExoApp->GetSoundObjectById(*p);
        obj->RemoveFromArea();
    }
}
